#include <imx6ull.h>

#define IO27_BIT 27

void led_init(void) {
    /* 设置IOMUXC控制器将管教复用为GPIO功能 */
    IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO27 &= ~(0xf);
    IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO27 |= 0x5;

    /* 设置GPIO管脚方向为输出 */
    GPIO1->GDIR |= (0x1 << IO27_BIT);
}

void led_on(void) {
    /* 设置GPIO管脚输出高电平 */
    GPIO1->DR |= (0x1 << IO27_BIT);

    /* 打开GPIO管脚的时钟信号*/
    CCM_CCGR1 |= (0x3 << 26);
}


void led_off(void) {
    /* 设置GPIO管脚输出低电平 */
    GPIO1->DR &= ~(0x1 << IO27_BIT);
}

void delay_time(uint32_t times) {
    uint32_t i, j;
    for (i = 0; i < times * 1000; i++) {
        for (j = 0; j < 50000; j++) {}
    }
    return;
}


void led_test(void) {
    led_init();

    while(1) {
        led_on();

        delay_time(2);

        led_off();
        
        delay_time(2);
    }
    return;
}
