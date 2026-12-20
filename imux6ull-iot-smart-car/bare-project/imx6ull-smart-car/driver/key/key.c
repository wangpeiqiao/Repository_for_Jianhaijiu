#include "imx6ull.h"

#define IO26_BIT 26
#define KEY_PRESS 1
#define KEY_UNPRESS 0

void key_init(void) {
    /* 打开GPIO管脚的时钟信号*/
    CCM_CCGR1 |= (0x3 << IO26_BIT);

    /* 设置IOMUXC控制器将管教复用为GPIO功能 */
    IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO26 &= ~(0xf);
    IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO26 |= 0x5;

    /* 设置GPIO管脚方向为输入 */
    GPIO1->GDIR &= ~(0x1 << IO26_BIT);
}

// 按下按键，管脚处于低电平；松开按键，管脚处于高电平
int judge_key_press(void) {
    int is_press = (GPIO1->PSR >> IO26_BIT) & 0x1;

    return is_press == 0 ? KEY_PRESS : KEY_UNPRESS;
}

void key_test(void) {
    led_init();
    key_init();

    while (1)
    {
        if (judge_key_press()) {
            led_on();
        } else {
            led_off();
        }
    }
    return;
}
