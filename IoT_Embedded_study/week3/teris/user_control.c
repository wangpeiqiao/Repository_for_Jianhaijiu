#include "user_control.h"
#include "user_print.h"

struct termios tm_old;

int getch(void) {
	struct termios tm;

	// get init config
	tcgetattr(0, &tm_old);
	// get default config
	cfmakeraw(&tm);
	// set default config
	tcsetattr(0, TCSANOW, &tm);

	int ch = getchar();

	tcsetattr(0, TCSANOW, &tm_old);
	return ch;
}

void revover_attribute(void) {
    tcsetattr(0, TCSANOW, &tm_old);
}

void alarm_us(int n) {
    struct itimerval val = {
        .it_interval = {
            .tv_sec = 0,
            .tv_usec = n
        },
        .it_value = {
            .tv_sec = 0,
            .tv_usec = n
        }
    };
    
    setitimer(ITIMER_REAL, &val, NULL);
    return;
}

static bool judge_matrix_line(int line) {
    for (int i = 0 ; i < 28; i++) {
        if (matrix[line][i] != 0) {
            return false;  // line is not empty
        }
    }
    return true;  // line is empty
}

static bool judge_game_over(void) {
    for (int i = 0; i < 24; i++) {
        if (judge_matrix_line(i)) {  // line is empty
            return false;  // game not over
        }
    }
    return true; // game over
}

static void game_over(void)
{
    printf("\33[32;9H\033[31m**********  Game Over  ********\33[0m");
    //光标显示
    printf("\33[?25h");
    printf("\n\n");
}

void sig_handler(int signum) {
    (void *)&signum;
    move_down();

    if (judge_game_over()) {
        game_over();
        revover_attribute();
        exit(0);
    }
}

void fall_down(void) {
    while(1) {
        if (move_down()) {
            return;
        }
    }
}

void key_control(void) {
    while (1) {
        int ch = getch();

        if (ch == 'q' || ch == 'Q') {
            break;
        }
        if (ch == '\r' || ch == '\n') {
            fall_down();
        } else if (ch == '\33') {
            ch = getch();
            if (ch == '[') {
                ch = getch();
                switch (ch) {
                    case 'A':
                        change_shape();
                        break;
                    case 'B':
                        move_down();
                        break;
                    case 'C':
                        move_right();
                        break;
                    case 'D':
                        move_left();
                        break;
                    default:
                        break;
                }
            }
        }
    }
    game_over();
}

void destroy_cond_lines(void) {
    for (int i = 0; i < 24; i++) {
        bool flag = true;
        for (int j = 0; j < 28; j++) {
            if (matrix[i][j] == 0) {
                flag = false;
                break;
            }
        }
        if (flag) {
            score += 10;
            if (score % 100 == 0) {
                level++;
                tm /= 2;
                alarm_us(tm);
            }

            for (int k = i; k > 0; k--) {
                for (int j = 0; j < 28; j++) {
                    matrix[k][j] = matrix[k - 1][j];
                }
            }

            print_matrix();
            print_score_level();
        }
    }
}
