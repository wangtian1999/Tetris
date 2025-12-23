#ifndef TETRIS_H
#define TETRIS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <sys/time.h>

// 1. 基础常量定义
#define WIDTH 10
#define HEIGHT 20

// 2. 数据结构定义

// 方块结构体
typedef struct {
    int x, y;           // 方块在地图上的坐标
    int type;           // 方块类型 (0-6)
    int rotation;       // 旋转状态 (0-3)
    int data[4][4];     // 当前形状的矩阵数据 (4x4)
} Tetromino;

// 3. 全局变量声明
extern int map[HEIGHT][WIDTH];         // 游戏地图
extern struct termios orig_termios;    // 原始终端属性
extern Tetromino current_block;        // 当前活动的方块 (Phase 2新增)
extern int game_over;                  // 游戏结束标志 (Phase 3新增)
extern int score;                      // 分数 (Phase 4新增)
extern int level;                      // 等级 (Phase 4新增)

// 4. 函数原型声明

// 终端控制函数
void enable_raw_mode();
void disable_raw_mode();
int kbhit();
void clear_screen();

// 渲染函数
void draw_map();
void draw_block(Tetromino *block);
void init_block(Tetromino *block);

// 逻辑函数
int check_collision(Tetromino *block);
void rotate_block(Tetromino *block);
void lock_block(Tetromino *block);
void spawn_block();
void check_lines(); // (Phase 4新增)

#endif // TETRIS_H
