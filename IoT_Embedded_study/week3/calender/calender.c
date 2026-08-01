#include <stdio.h>

#define MAX_MONTH 12
// 每月对应的天数
const int month_days[MAX_MONTH] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const char *weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

int Isleap(int year) {
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 !=0)) {
        return 1;
    }
    return 0;
}

int Total_day(int month, int day, int isLeap) {
    int total_day = 0;
    for (int i = 0; i < month - 1; i++) {
        total_day += month_days[i];
        if (i == 1) {
            total_day += isLeap;  // 2月需要根据是否闰年+1
        }
    }
    return total_day += day;
}

int count_week(int y, int m, int d) {
    if (m == 1 || m == 2) {
        y -= 1;
        m += 12;
    }

    return (d + 2 * m + 3 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400 + 1) % 7;
}

void display_week(int year, int month, int day, int isLeap) {
    int week = count_week(year, month, day);
    printf("%d-%d-%d is %s.\n", year, month, day, weekdays[week]);
    return;
}

void display_month(int year, int month, int isLeap) {
    printf("\t\t%d year %d month\t\n", year, month);
    printf("SUN\tMON\tTUE\tWED\tTHU\tFRI\tSAT\n");

    int space = count_week(year, month, 1);
    for (int i = 0; i < space; i++) {
        printf("\t");
    }

    int days = month_days[month - 1];
    days = (month == 2) ? days + isLeap : days;
    for (int i = 1; i <= days; i++) {
        printf("%d\t", i);
        if ((i + space) % 7 == 0) {
            printf("\n");
        }
    }
    return;
}

int main() {
    // 1、main()函数从键盘输入一个三个数，分别是年，月，日（例如,2015 3 4），
    int year = 0, month = 0, day = 0;
    printf("Please input year:");
    scanf("%d", &year);
    printf("Please input month:");
    scanf("%d", &month);
    printf("Please input day:");
    scanf("%d", &day);
    printf("\n");

    if (month < 1 || month > 12 || day < 1 || day > 31) {
        printf("input data is error!\n");
        return -1;
    }

    // 2、设计一个Isleap()函数，判断从键盘输入的日期，是不是闰年。
    int is_leap = Isleap(year);
    if (is_leap) {
        printf("%d-%d-%d is leap year.\n", year, month, day);
    } else {
        printf("%d-%d-%d is not leap year.\n", year, month, day);
    }
    printf("\n");

    int total_day = Total_day(month, day, is_leap);
    printf("%d-%d-%d is %d day of this year.\n", year, month, day, total_day);
    printf("\n");

    display_week(year, month, day, is_leap);
    printf("\n");

    display_month(year, month, is_leap);

    return 0;

}