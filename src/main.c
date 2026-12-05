#include "gpio.h"

static void delay_nop(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

int main(void) {
    gpio_clock_enable(GPIOB);
    gpio_clock_enable(GPIOA);

    gpio_config_t led_cfg = {
        .pin   = 3U,
        .mode  = GPIO_MODE_OUTPUT,
        .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_LOW,
        .pull  = GPIO_PULL_NONE
    };
    gpio_init(GPIOB, &led_cfg);

    gpio_config_t btn_cfg = {
        .pin   = 0U,
        .mode  = GPIO_MODE_INPUT,
        .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_LOW,
        .pull  = GPIO_PULL_UP
    };
    gpio_init(GPIOA, &btn_cfg);

    while (1) {
        if (!gpio_read(GPIOA, 0U)) {
            gpio_write(GPIOB, 3U, true);
        } else {
            gpio_toggle(GPIOB, 3U);
            delay_nop(100000U);
        }
    }
}