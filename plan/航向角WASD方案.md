# W/A/S/D 航向角（yaw）方案 —— 已合入

> 状态：**已合入工程**
> 最后更新：2026-09-19

## 一、最终行为

| 按键 | 平移 | 转向 | 说明 |
|------|------|------|------|
| `W` | 前进 `cmd_x = cmd_y = -500` | 锁定当前航向，直行不跑偏 | 航向环闭环 |
| `S` | 后退 `cmd_x = cmd_y = +500` | 同上 | 航向环闭环 |
| `A` | **不动** `cmd_x = cmd_y = 0` | 目标航向 **+4°** → 左转 4 度 | 航向环闭环步进 |
| `D` | **不动** `cmd_x = cmd_y = 0` | 目标航向 **-4°** → 右转 4 度 | 航向环闭环步进 |
| 500ms 无有效命令 | 停车 | 航向环留给中断收尾 | 转到位后自动退出 |

**A/D 是闭环步进**：每收到一次命令只把"目标航向"改 4 度，实际转多少由航向环闭环保证；
转到位（误差 < 1°）且已停车后，中断自动退出闭环，避免停车时跟扰动较劲。

```
                    ┌─ W/S ─► yaw_target = 当前 yaw（锁定）
主循环 wasd_cmd() ──┤
                    └─ A/D ─► yaw_target ±= 4°（步进）
                                    │
                                    ▼
              航向环 PD(5ms) ─► zhuan_su ─► driver_motor_servo(左+zhuan_su, 右-zhuan_su)
                    ▲                          │
                    └──── yaw (EKF, 1ms) ◄─────┘
```

### 变量归属（一个变量只由一个执行体写）

| 变量 | 谁写 | 谁读 |
|------|------|------|
| `cmd_x` / `cmd_y` | 主循环 | 中断 20ms 速度环 |
| `yaw_target` | 主循环 | 中断 5ms 航向环 |
| `heading_lock` | 主循环置 1；中断转到位后清 0 | 中断 5ms |
| `zhuan_su` | **只有中断** | 中断 1ms 驱动输出 |

> `zhuan_su` 必须只由中断写。主循环直接写 `zhuan_su` 会在 5ms 内被覆盖掉（这是早期 A/D 不生效的原因）。

## 二、改动清单

### 1. `project/code/algorithm/my_pid.h` / `.c`
```c
extern PID_TypeDef heading_pid;                              // .h
PID_TypeDef heading_pid;                                     // .c
PID_Init(&heading_pid, 25.0f, 0.0f, 0.0f, -800.0f, 800.0f);  // PID_All_Init()
```

### 2. `project/code/configuration/my_common.h`
```c
extern int32 cmd_x;         // 左轮目标速度（进速度环 → 腿部舵机，负责平移）
extern int32 cmd_y;         // 右轮目标速度
extern int32 zhuan_su;      // 转向差速输出（由航向环产生）
extern float yaw_target;    // 航向角目标（度）
extern uint8 heading_lock;  // 1 = 航向闭环使能

float wrap180(float a);     // 角度规整到 [-180, 180]
```

### 3. `project/code/configuration/my_common.c`
```c
float yaw_target   = 0.0f;      // 航向角目标（度）
uint8 heading_lock = 0;         // 1 = 航向闭环使能

#define YAW_TURN_SIGN   (-1.0f)     // 输出极性：zhuan_su 负=左转、正=右转（反了改成 +1.0f）
#define YAW_DEADBAND    (1.0f)      // 航向到位死区（度）：停车后误差小于它才退出闭环

/* 角度规整到 [-180, 180]，避免 atan2 的 ±180 跳变造成猛打方向 */
float wrap180(float a)
{
    while(a >  180.0f) a -= 360.0f;
    while(a < -180.0f) a += 360.0f;
    return a;
}
```

`pit0_callback()` 的 5ms 分支末尾：
```c
    /* ---- 航向角闭环：产生转向差速 zhuan_su ---- */
    if(heading_lock)
    {
        // 误差先规整到 ±180 再送 PD（setpoint 取 yaw+规整误差，等价于用规整后的误差做 PD）
        float err = wrap180(yaw_target - yaw);

        zhuan_su = (int32)(YAW_TURN_SIGN * Positional_PD_Compute(&heading_pid, yaw + err, yaw));

        // 已停车(cmd 全 0)且转到目标附近 → 退出闭环，避免停车时跟扰动较劲
        if(cmd_x == 0 && cmd_y == 0 && fabsf(err) < YAW_DEADBAND)
        {
            heading_lock = 0;
            zhuan_su = 0;
        }
    }
    else
    {
        zhuan_su = 0;
    }
```

> 第 118 行 `driver_motor_servo(left_speed+zhuan_su, right_speed-zhuan_su);` **保持原样**。
> 因为 `my_driver.c` 内部 `dl = -left_speed_xing` 已把左轮取反，这个写法本身就是正确的差速。

### 4. `project/user/main_cm7_0.c`
```c
/* ---------------- 遥控参数 ---------------- */
#define SPEED_GO        500     // W/S 前进后退速度
#define YAW_STEP        4.0f    // A/D 每收到一次命令转动的角度（度）
#define CMD_TIMEOUT     5       // 5×100ms = 500ms 无有效命令则停车

static uint8 cur_key = 0;       // 当前按键，用于判断命令是否"变化"

static uint8 wasd_cmd(uint8 ch)
{
    switch(ch)
    {
        case 'w': case 'W':
            cmd_x = -SPEED_GO;
            cmd_y = -SPEED_GO;
            if(!heading_lock || ch != cur_key) yaw_target = yaw;  // 未在跟踪或换键 → 锁当前航向
            heading_lock = 1;
            break;

        case 's': case 'S':
            cmd_x =  SPEED_GO;
            cmd_y =  SPEED_GO;
            if(!heading_lock || ch != cur_key) yaw_target = yaw;
            heading_lock = 1;
            break;

        case 'a': case 'A':
            cmd_x = 0;                              // 原地转，不给平移量
            cmd_y = 0;
            if(!heading_lock) yaw_target = yaw;             // 首次进入闭环：先对齐当前航向
            yaw_target = wrap180(yaw_target + YAW_STEP);    // 左转 4 度
            heading_lock = 1;
            break;

        case 'd': case 'D':
            cmd_x = 0;
            cmd_y = 0;
            if(!heading_lock) yaw_target = yaw;             // 首次进入闭环：先对齐当前航向
            yaw_target = wrap180(yaw_target - YAW_STEP);    // 右转 4 度
            heading_lock = 1;
            break;

        default:
            return 0;               // 其它字符不处理，超时后自动停车
    }
    cur_key = ch;
    return 1;
}
```

主循环超时分支：
```c
if(no_cmd_count >= CMD_TIMEOUT) // 超时判断：5×100ms=500ms
{
    cmd_x = 0;
    cmd_y = 0;
    cur_key = 0;        // 下次按键重新锁航向
    // 航向环不在这里关：留给中断，等转到位后自行退出，
    // 否则 A/D 那 4 度可能还没转完就被掐断
}
```

## 三、几个设计点

**① 首次按 A/D 会先对齐当前航向**
`if(!heading_lock) yaw_target = yaw;` 这句必须有。否则 `yaw_target` 还是上电初值 0，
第一次按 A 会变成"转到绝对 4°"，可能一下子甩个大角度。

**② 航向环不随超时立即关闭**
超时只清 `cmd_x/cmd_y`。若立刻把 `heading_lock` 清零，A/D 的 4 度可能还没转完就被掐断。
改由中断判断"已停车 且 误差 < `YAW_DEADBAND`"才退出闭环。

**③ 每收到一次字符就步进 4 度**
上位机按住 A/D 若连发字符（约 100ms 一次），按住就会连续以 4° 累加。
若想改成"一次按键只转 4°"，在 A/D 分支最前面加一句 `if(ch == cur_key) break;` 即可。

## 四、上电自检

1. 通电后手推车转 90°，看 `yaw` 是否逆时针为正、顺时针为负。
2. 按一次 `A`：应左转约 4° 后停住；连按 5 次约 20°。`D` 同理右转。
   - 左右反了 → 把 A、D 两行的 `+ YAW_STEP` / `- YAW_STEP` 对调。
   - 转角偏小/偏大 → 调 `YAW_STEP`；抖动或不收敛 → 调 `heading_pid.kp`（默认 25）。
3. 按 `W` 走 3 米：应基本走直线。画龙 → 降 `kp`；跑偏拉不回 → 升 `kp`。
4. 若 `W` 直行时越修越偏，把 `my_common.c` 的 `YAW_TURN_SIGN` 改成 `+1.0f`。

## 五、注意

- 上电前 4 秒（`system_count<4000`）强制 `driver_motor_servo(0,0)`，航向环此时不执行，属正常。
- 航向环跑 5ms（200Hz），主循环 100ms 只负责发指令。
- `yaw` 来自 EKF 四元数；若磁力计未参与融合，长时间会缓慢漂移，短时遥控够用。
- `A`/`D` 时 `cmd_x = cmd_y = 0`，腿部舵机回中，所以只转不跑；若发现跟着走，检查舵机中值。
- 小角度（4°）时 PD 输出很小（kp=25 × 4° = 100，远低于限幅 800），转得会比较慢，属正常。
  嫌慢可加大 `kp`，但会让 W 直行时更抖，需折中。

## 六、构建配置修复（2026-09-19 追加）

### 现象
编译报 9 个 `Error[Pe020]: identifier "cmd_x"/"cmd_y"/"yaw_target"/"heading_lock" is undefined`，
全部集中在 `main_cm7_0.c`。

### 根因
`project/iar/project_config/cyt4bb7_cm_7_0.ewp` 的头文件搜索路径里，有 6 条是**绝对路径且指向旧工程**：

```
E:\A\E\project\user
E:\A\E\project\code
E:\A\E\project\code\peripheral
E:\A\E\project\code\driver
E:\A\E\project\code\configuration
E:\A\E\project\code\algorithm
```

工程从 `E:\A\E` 复制到 `E:\A\G` 后没有更新这些路径。于是 `zf_common_headfile.h` 里的裸包含
`#include "my_common.h"` 实际读到的是 **`E:\A\E` 里的旧头文件**，看不到新增的 extern。
（`my_pid.h` / `my_imu.h` 等用的是 `../../project/code/...` 相对写法，所以能正确解析。）

### 修复
6 条绝对路径全部改为 `$PROJ_DIR$` 相对路径，与 `cm7_1` 工程风格统一：

```
$PROJ_DIR$\..\..\user
$PROJ_DIR$\..\..\code
$PROJ_DIR$\..\..\code\peripheral
$PROJ_DIR$\..\..\code\driver
$PROJ_DIR$\..\..\code\configuration
$PROJ_DIR$\..\..\code\algorithm
```

同时给 `cyt4bb7_cm_7_1.ewp` 补上 `code` 的 4 个子目录（它原本只有 `..\..\code`，
裸包含 `my_common.h` 同样找不到）。

### 副作用
- 改完需在 IAR 里**关闭工程重新打开**（让工程文件重新加载），再 `Project → Rebuild All`。
- 该修复让工程以后**再复制/移动目录也不会复发**同类问题。

### 教训
给这个工程加新头文件后，若出现 "identifier undefined" 但文件明明写对了，
优先检查 `.ewp` 的 `CCIncludePath2` 是否还有 `E:\A\E` 这类旧绝对路径。
