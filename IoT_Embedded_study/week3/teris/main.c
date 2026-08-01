#include "user_print.h"
#include "user_control.h"
#include <signal.h>

void print_start_ui(void) {
    printf("\033[2J");
	for (int i = 10; i <= 56; i++) {
		printf("\033[%d;%dH\033[43m \033[0m", 5, i);
		printf("\033[%d;%dH\033[43m \033[0m", 30, i);
	}
	for (int i = 5; i <= 30; i++) {
		printf("\033[%d;%dH\033[43m  \033[0m", i, 10);
		printf("\033[%d;%dH\033[43m  \033[0m", i, 40);
		printf("\033[%d;%dH\033[43m  \033[0m", i, 56);
	}
	for (int i = 40; i <= 56; i++) {
		printf("\033[%d;%dH\033[43m \033[0m", 12, i);
	}

	printf("\033[%d;%dHscore: \033[0m", score_y, score_x);
	printf("\033[%d;%dHlevel: \033[0m", level_y, level_x);

    fflush(NULL);
}


void init_game_ui(void) {
    print_start_ui();

    getch();

    srandom((unsigned int)time(NULL));

    dynamic_mode = random() % MODE_MAX_VALUE;
    dynamic_shape = random() % SHAPE_MAX_VALUE;
    dynamic_color = random() % COLOR_MAX_VALUE + COLOR_BASE_NUM;
    dynamic_x = init_x;
    dynamic_y = init_y;

    print_shape_mode(dynamic_mode, dynamic_shape, dynamic_x, dynamic_y, dynamic_color);

    print_next_shape();
    printf("\033[?25l");
}



int main() {
    init_game_ui();

    if (signal(SIGALRM, sig_handler) == SIG_ERR) {
        printf("set timer signal failed!\n");
        return -1;
    }

    alarm_us(tm);

    key_control();

    return 0;
}