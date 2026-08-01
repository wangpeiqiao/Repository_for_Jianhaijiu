#include "user_print.h"
#include "user_control.h"

#define SHAPE_ARRAY_LEN 16
#define PRINT 1
#define MATRIX_HEIGHT 29

void print_shape_mode(int mode, int shape, int x, int y, int color) {
    int cur_x = x;
    int cur_y = y;
    for (int i = 0; i < SHAPE_ARRAY_LEN; i++) {
        if (i != 0 && i % 4 == 0) {
            cur_y++;
            cur_x = x;
        }
        if (shapes[mode][shape][i] == PRINT) {
            printf("\033[%d;%dH\033[%dm[]\033[0m", cur_y, cur_x, color);
        }
        cur_x += 2;
    }
    fflush(NULL);
    return;
}

void erase_last_shape(int mode, int shape, int x, int y) {
    int cur_x = x;
    int cur_y = y;
    for (int i = 0; i < SHAPE_ARRAY_LEN; i++) {
        if (i != 0 && i % 4 == 0) {
            cur_y++;
            cur_x = x;
        }
        if (shapes[mode][shape][i] == PRINT) {
            printf("\033[%d;%dH  \033[0m", cur_y, cur_x);
        }
        cur_x += 2;
    }
    fflush(NULL);
    return;
}

void init_new_shape(void) {
    dynamic_mode = next_mode;
    dynamic_shape = next_shape;
    dynamic_color = next_color;

    dynamic_x = init_x;
    dynamic_y = init_y;
    print_shape_mode(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y, dynamic_color);
    return;
}

void print_next_shape(void) {
    erase_last_shape(next_mode, next_shape, next_x, next_y);

    next_mode = random() % MODE_MAX_VALUE;
    next_shape = random() % SHAPE_MAX_VALUE;
    next_color = random() % COLOR_MAX_VALUE + COLOR_BASE_NUM;

    print_shape_mode(next_mode, next_shape, next_x, next_y, next_color);
    return;
}

static void store_current_shape(void) {
    int m_line = dynamic_y - matrix_origin_y;
    int m_column = dynamic_x - matrix_origin_x;

    for (int i = 0; i < SHAPE_ARRAY_LEN; i++) {
        if (i != 0 && i % 4 == 0) {
            m_line++;
            m_column = dynamic_x - matrix_origin_x;
        }
        if (shapes[dynamic_mode][dynamic_shape][i] == PRINT) {
            matrix[m_line][m_column] = dynamic_color;
            matrix[m_line][m_column + 1] = dynamic_color;
        }
        m_column += 2;
    }
}

void change_shape(void) {
	int cur_shape = (dynamic_shape + 1) % 4;

    // right bound exceeded 
    if (dynamic_x + 2 * (4 - shapes[dynamic_mode][cur_shape][16] - 1) > 39) {
        return;
    }
    if (dynamic_y + (4 - shapes[dynamic_mode][cur_shape][17] - 1) > MATRIX_HEIGHT) {
        return;
    }


	erase_last_shape(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y);
	print_shape_mode(dynamic_mode, cur_shape, dynamic_x, dynamic_y, dynamic_color);
	dynamic_shape = cur_shape;
    return;
}

static int judge_shape(int mode, int shape, int x, int y) {
    int m_line = y - matrix_origin_y;
    int m_column = x - matrix_origin_x;

    for (int i = 0; i < SHAPE_ARRAY_LEN; i++) {
        if (i != 0 && i % 4 == 0) {
            m_line++;
            m_column = x - matrix_origin_x;
        }
        if (shapes[mode][shape][i] == PRINT && matrix[m_line][m_column] != 0) {
            return 1;
        }
        m_column += 2;
    }
    return 0;
}

int move_down(void) {
    // chudi huo pengzhuang
    if ((dynamic_y + (4 - shapes[dynamic_mode][dynamic_shape][17]) - 1 >= MATRIX_HEIGHT) 
        || (judge_shape(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y + 1) != 0)) {

        store_current_shape();
        init_new_shape();

        destroy_cond_lines();

        print_next_shape();

        return 1;
    }

	erase_last_shape(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y);
    dynamic_y++;
	print_shape_mode(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y, dynamic_color);
    return 0;
}

void move_left(void) {
	if (dynamic_x <= 12) {
        return;
    }
    if (judge_shape(dynamic_mode, dynamic_shape, dynamic_x - 2, dynamic_y) == 1) {
        return;
    }

	erase_last_shape(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y);
    dynamic_x -= 2;
	print_shape_mode(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y, dynamic_color);
    return;
}

void move_right(void) {
    if (dynamic_x + 2 * (4 - shapes[dynamic_mode][dynamic_shape][16]) - 1 >= 39) {
        return;
    }
    if (judge_shape(dynamic_mode, dynamic_shape, dynamic_x + 2, dynamic_y) == 1) {
        return;
    }

	erase_last_shape(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y);
	dynamic_x += 2;
	print_shape_mode(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y, dynamic_color);
    return;
}

void print_matrix(void) {
    for (int i = 0; i < 24; i++) {
        for (int j = 0; j < 28; j += 2) {
            if (matrix[i][j] == 0) {
                printf("\033[%d;%dH\033[0m  \033[0m",
                    i + matrix_origin_y, j + matrix_origin_x);
            } else {
                printf("\033[%d;%dH\033[%dm[]\033[0m",
                    i + matrix_origin_y, j + matrix_origin_x, matrix[i][j]);
            }
        }
    }
    return;
}

void print_score_level(void) {
    printf("\033[%d;%dHscore: %d\033[0m", score_y, score_x, score);
    printf("\033[%d;%dHlevel: %d\033[0m", level_y, level_x, level);
    fflush(NULL);
}