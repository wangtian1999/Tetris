# 俄罗斯方块开发计划 (Development Plan)

根据 `requirements.md` 文档，将开发过程划分为四个核心阶段。

## 第一阶段：基础设施与数据结构 (Infrastructure & Data Structures)

**目标**：建立游戏基础数据模型，实现终端环境初始化与清理。

1.  **定义常量与数据结构**
    *   定义地图尺寸：`WIDTH` (10), `HEIGHT` (20)。
    *   定义地图数组：`int map[HEIGHT][WIDTH]`。
    *   定义方块结构体：
        ```c
        typedef struct {
            int x, y;        // 当前坐标
            int type;        // 方块形状类型
            int rotation;    // 旋转状态
            int data[4][4];  // 当前形状矩阵
        } Tetromino;
        ```
    *   定义方块形状模板数组。

2.  **终端控制模块**
    *   `enable_raw_mode()`: 使用 `termios` 和 `stty` 命令进入 Raw 模式（禁用回显、行缓冲）。
    *   `disable_raw_mode()`: 恢复终端正常设置（`stty sane`）。
    *   `kbhit()`: 封装 `select` 系统调用，实现非阻塞键盘监听。

## 第二阶段：核心渲染与输入 (Rendering & Input)

**目标**：在终端绘制游戏界面，并能响应用户按键。

1.  **绘制系统**
    *   `draw_map()`: 遍历二维数组绘制已固定的方块和边框。
    *   `draw_block(Tetromino *block)`: 绘制当前正在下落的活动方块。
    *   `clear_screen()`: 使用 ANSI 转义序列刷新屏幕。

2.  **输入响应**
    *   实现主循环框架。
    *   集成 `kbhit()` 读取按键（左、右、旋转、加速、退出）。
    *   简单的输入测试：按键后在屏幕打印对应操作，验证非阻塞读取成功。

## 第三阶段：核心游戏逻辑 (Core Mechanics)

**目标**：实现方块的生成、移动、旋转及碰撞检测。

1.  **运动逻辑**
    *   `spawn_block()`: 随机生成一个新的方块置于顶部。
    *   `move_block(x, y)`: 更新方块坐标。
    *   `rotate_block()`: 计算方块旋转后的矩阵。

2.  **碰撞检测**
    *   `check_collision(Tetromino *block)`: 核心判断函数。
        *   检测是否越过左右边界。
        *   检测是否触底。
        *   检测是否与地图中已存在的方块重叠 (`map[y][x] != 0`)。

3.  **整合逻辑**
    *   将移动和旋转操作与碰撞检测结合：如果移动/旋转后发生碰撞，则撤销该操作。

## 第四阶段：游戏规则与完善 (Game Rules & Polish)

**目标**：实现消除、得分、游戏结束判断及难度控制。

1.  **锁定与消除**
    *   `lock_block()`: 当方块无法下落时，将其数据写入 `map` 数组。
    *   `check_lines()`: 遍历地图，检测满行。
    *   `remove_lines()`: 消除满行，上方方块下移，并更新分数。

2.  **游戏流程控制**
    *   **自动下落**：利用 `usleep` 或 `select` 超时机制控制下落节奏。
    *   **难度调节**：根据分数或消除行数减少等待时间（加速）。
    *   **游戏结束**：在 `spawn_block` 时若发生碰撞，判定为 Game Over。

3.  **最终完善**
    *   添加简单的 UI 信息（分数显示、操作提示）。
    *   代码清理与注释补充。
