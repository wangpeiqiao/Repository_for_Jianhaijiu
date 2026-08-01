#ifndef __USER_CONTROL__
#define __USER_CONTROL__

#include <sys/time.h>
#include <termios.h>
#include <unistd.h>
#include <stdbool.h>

int getch(void);
void alarm_us(int n);
void sig_handler(int signum);
void key_control(void);
void destroy_cond_lines(void);

#endif