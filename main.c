#include "tetris.h"

// 全局变量定义
int map[HEIGHT][WIDTH] = {0};
struct termios orig_termios;
Tetromino current_block;
int game_over = 0;
int score = 0;
int level = 1;
long drop_interval_us = 500000; // 初始速度 0.5秒

// 7种方块的形状定义 (4x4矩阵)
// I, J, L, O, S, T, Z
const int shapes[7][4][4] = {
    // I
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
    // J
    {{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // L
    {{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // O
    {{1,1,0,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}},
    // S
    {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}},
    // T
    {{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // Z
    {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}
};

// 辅助函数：恢复终端设置（用于 atexit）
void reset_terminal() {
    disable_raw_mode();
}

// 开启 Raw Mode：禁用回显和行缓冲
void enable_raw_mode() {
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) {
        perror("tcgetattr");
        exit(1);
    }
    atexit(reset_terminal);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        perror("tcsetattr");
        exit(1);
    }
}

// 关闭 Raw Mode：恢复原始设置
void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

// 检测键盘是否有输入 (非阻塞)
int kbhit() {
    struct timeval tv = {0L, 0L}; 
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
}

// 清屏并移动光标到左上角
void clear_screen() {
    printf("\033[2J\033[H");
}

// 初始化方块
void init_block(Tetromino *block) {
    block->x = WIDTH / 2 - 2;
    block->y = 0;
    block->type = rand() % 7;
    block->rotation = 0;
    memcpy(block->data, shapes[block->type], sizeof(block->data));
}

// 检测碰撞
// 返回 1 表示碰撞，0 表示无碰撞
int check_collision(Tetromino *block) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (block->data[i][j]) {
                int map_x = block->x + j;
                int map_y = block->y + i;

                // 1. 检查边界 (左右和底部)
                if (map_x < 0 || map_x >= WIDTH || map_y >= HEIGHT) {
                    return 1;
                }

                // 2. 检查与地图中已固定方块的碰撞
                if (map_y >= 0 && map[map_y][map_x]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// 旋转方块
void rotate_block(Tetromino *block) {
    Tetromino temp = *block;
    int n = 4; // 矩阵大小 4x4
    
    // 顺时针旋转 90 度
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp.data[j][n - 1 - i] = block->data[i][j];
        }
    }

    // 尝试旋转，如果碰撞则撤销
    if (!check_collision(&temp)) {
        *block = temp;
    }
}

// 检查并消除满行
void check_lines() {
    int lines_cleared = 0;
    
    // 从下往上扫描
    for (int y = HEIGHT - 1; y >= 0; y--) {
        int is_full = 1;
        for (int x = 0; x < WIDTH; x++) {
            if (map[y][x] == 0) {
                is_full = 0;
                break;
            }
        }

        if (is_full) {
            lines_cleared++;
            // 消除当前行：将上方所有行下移
            for (int k = y; k > 0; k--) {
                for (int x = 0; x < WIDTH; x++) {
                    map[k][x] = map[k-1][x];
                }
            }
            // 顶行清空
            for (int x = 0; x < WIDTH; x++) {
                map[0][x] = 0;
            }
            // 因为当前行被上方行覆盖，需要重新检查当前行 (y++)
            y++;
        }
    }

    // 更新分数和等级 (仅更新数值，不影响速度)
    if (lines_cleared > 0) {
        int points[] = {0, 100, 300, 500, 800}; // 1-4行的得分
        score += points[lines_cleared];
        
        // 简单等级系统：每1000分升一级 (仅作为显示)
        // 移除自动加速逻辑
        // level = 1 + score / 1000;
        // long new_interval = 500000 - (level - 1) * 50000;
        // drop_interval_us = (new_interval < 100000) ? 100000 : new_interval;
    }
}

// 将方块锁定到地图上
void lock_block(Tetromino *block) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (block->data[i][j]) {
                int map_x = block->x + j;
                int map_y = block->y + i;
                if (map_y >= 0 && map_y < HEIGHT && map_x >= 0 && map_x < WIDTH) {
                    map[map_y][map_x] = block->type + 1; 
                }
            }
        }
    }
    check_lines(); // 锁定后检查消行
}

// 生成新方块
void spawn_block() {
    init_block(&current_block);
    // 生成时即发生碰撞 -> 游戏结束
    if (check_collision(&current_block)) {
        game_over = 1;
    }
}

// 绘制地图和固定方块
void draw_map() {
    printf("\033[H");
    
    // 顶部不需要边框，但为了对齐，我们假设顶部是开放的
    // 直接开始绘制每一行
    for (int y = 0; y < HEIGHT; y++) {
        // 左边框 (紫色)
        printf("\033[35m■ \033[0m");
        
        for (int x = 0; x < WIDTH; x++) {
            int is_active_block = 0;
            int bx = x - current_block.x;
            int by = y - current_block.y;
            
            if (bx >= 0 && bx < 4 && by >= 0 && by < 4) {
                if (current_block.data[by][bx]) {
                    // 活动方块 (蓝色)
                    printf("\033[34m■ \033[0m");
                    is_active_block = 1;
                }
            }

            if (!is_active_block) {
                if (map[y][x]) {
                    // 固定方块 (蓝色)
                    printf("\033[34m■ \033[0m");
                } else {
                    // 空白
                    printf("  "); 
                }
            }
        }
        // 右边框 (紫色)
        printf("\033[35m■ \033[0m\r\n");
    }

    // 底部边框 (紫色)
    for(int x = 0; x < WIDTH + 2; x++) {
        printf("\033[35m■ \033[0m");
    }
    printf("\r\n");

    // 底部信息 (红色)
    printf("\033[31mLevel:%-4d\033[0m", level);
    // 填充中间空白以右对齐 Score
    // 宽度计算: (WIDTH + 2) * 2 是总字符宽度
    // Level:... 约占 10 字符
    // Score:... 约占 10 字符
    int padding = (WIDTH + 2) * 2 - 20; 
    if (padding < 0) padding = 0;
    for (int i = 0; i < padding; i++) printf(" ");
    
    printf("\033[31mScore:%d\033[0m\r\n", score);
}

// 显示帮助信息
void show_help() {
    clear_screen();
    printf("=== Tetris Help ===\r\n");
    printf("Controls:\r\n");
    printf("  W : Rotate\r\n");
    printf("  A : Move Left\r\n");
    printf("  S : Soft Drop\r\n");
    printf("  D : Move Right\r\n");
    printf("  Q : Quit Game\r\n");
    printf("-------------------\r\n");
    printf("Press any key to continue...\r\n");
    
    while (1) {
        if (kbhit()) {
            getchar();
            break;
        }
        usleep(10000);
    }
}

// 选择难度
void select_difficulty() {
    clear_screen();
    printf("=== Tetris Difficulty Selection ===\r\n");
    printf("Select drop speed (1-9):\r\n");
    printf("1. Very Slow (1.0s)\r\n");
    printf("2. Slow      (0.8s)\r\n");
    printf("3. Normal    (0.6s)\r\n");
    printf("4. Fast      (0.5s)\r\n");
    printf("5. Faster    (0.4s)\r\n");
    printf("6. Very Fast (0.3s)\r\n");
    printf("7. Super     (0.2s)\r\n");
    printf("8. Hyper     (0.1s)\r\n");
    printf("9. Insane    (0.05s)\r\n");
    printf("-----------------------------------\r\n");
    printf("Press a number key to start...\r\n");

    while (1) {
        if (kbhit()) {
            char c = getchar();
            if (c >= '1' && c <= '9') {
                int selection = c - '0';
                level = selection;
                
                // 映射速度 (微秒)
                switch (selection) {
                    case 1: drop_interval_us = 1000000; break;
                    case 2: drop_interval_us = 800000; break;
                    case 3: drop_interval_us = 600000; break;
                    case 4: drop_interval_us = 500000; break;
                    case 5: drop_interval_us = 400000; break;
                    case 6: drop_interval_us = 300000; break;
                    case 7: drop_interval_us = 200000; break;
                    case 8: drop_interval_us = 100000; break;
                    case 9: drop_interval_us = 50000; break;
                }
                break;
            }
        }
        usleep(10000);
    }
}

// 主程序
int main() {
    srand(time(NULL));
    enable_raw_mode();
    
    // 游戏开始前显示帮助
    show_help();

    // 游戏开始前选择难度
    select_difficulty();
    
    spawn_block();

    // 计时器变量，用于控制自动下落
    struct timeval last_time, current_time;
    gettimeofday(&last_time, NULL);

    while (!game_over) {
        // 1. 绘制
        clear_screen();
        // printf("Controls: w(rotate)/a/s/d, q to quit.\r\n");
        draw_map();

        // 2. 输入处理
        if (kbhit()) {
            char c = getchar();
            Tetromino temp = current_block;
            
            if (c == 'q') {
                break;
            }
            else if (c == 'a') { // 左移
                temp.x--;
                if (!check_collision(&temp)) current_block = temp;
            }
            else if (c == 'd') { // 右移
                temp.x++;
                if (!check_collision(&temp)) current_block = temp;
            }
            else if (c == 's') { // 加速下落
                temp.y++;
                if (!check_collision(&temp)) current_block = temp;
            }
            else if (c == 'w') { // 旋转
                rotate_block(&current_block);
            }
        }

        // 3. 自动下落逻辑
        gettimeofday(&current_time, NULL);
        long elapsed_us = (current_time.tv_sec - last_time.tv_sec) * 1000000 + 
                          (current_time.tv_usec - last_time.tv_usec);

        if (elapsed_us > drop_interval_us) {
            Tetromino temp = current_block;
            temp.y++;
            
            if (check_collision(&temp)) {
                // 触底或碰到其他方块
                lock_block(&current_block);
                spawn_block();
            } else {
                current_block = temp;
            }
            last_time = current_time;
        }
        
        usleep(10000); // 10ms 循环延时
    }

    clear_screen();
    printf("GAME OVER!\r\n");
    printf("Final Score: %d\r\n", score);
    printf("Difficulty Level: %d\r\n", level);

    return 0;
}
