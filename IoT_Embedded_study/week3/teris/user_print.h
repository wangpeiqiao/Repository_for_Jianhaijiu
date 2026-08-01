#ifndef __USER_PRINT__
#define __USER_PRINT__
/*
    common print value
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define MODE_MAX_VALUE 7
#define SHAPE_MAX_VALUE 4
#define COLOR_MAX_VALUE 8
#define COLOR_BASE_NUM 40

extern int shapes[7][4][18];
extern int matrix[24][28];

// attrbute of right window
extern int next_mode;
extern int next_shape;
extern int next_color;
extern int next_x;
extern int next_y;

// init location
extern int init_x;
extern int init_y;
extern int matrix_origin_x;
extern int matrix_origin_y;

// dynamic change attrbute
extern int dynamic_x;
extern int dynamic_y;
extern int dynamic_mode;
extern int dynamic_shape;
extern int dynamic_color;

extern int tm;
extern int score_x;
extern int score_y;
extern int level_x;
extern int level_y;

extern int level;
extern int score;

void print_shape_mode(int mode, int shape, int x, int y, int color);
void erase_last_shape(int mode, int shape, int x, int y);
void print_next_shape(void);

void change_shape(void);
int move_down(void);
void move_left(void);
void move_right(void);

void print_matrix(void);
void print_score_level(void);

#endif