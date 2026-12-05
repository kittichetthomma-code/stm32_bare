#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32l031k6_reg.h"

typedef enum {
    GPIO_MODE_INPUT  = 0x0U,
    GPIO_MODE_OUTPUT = 0x1U,
    GPIO_MODE_AF     = 0x2U,
    GPIO_MODE_ANALOG = 0x3U
} gpio_mode_t;

typedef enum {
    GPIO_OTYPE_PP = 0x0U, /* Push-Pull */
    GPIO_OTYPE_OD = 0x1U  /* Open-Drain */
} gpio_otype_t;

typedef enum {
    GPIO_SPEED_LOW       = 0x0U,
    GPIO_SPEED_MEDIUM    = 0x1U,
    GPIO_SPEED_HIGH      = 0x2U,
    GPIO_SPEED_VERY_HIGH = 0x3U
} gpio_speed_t;

typedef enum {
    GPIO_PULL_NONE = 0x0U,
    GPIO_PULL_UP   = 0x1U,
    GPIO_PULL_DOWN = 0x2U
} gpio_pull_t;

typedef struct {
    uint8_t      pin;   /* 0..15 */
    gpio_mode_t  mode;
    gpio_otype_t otype;
    gpio_speed_t speed;
    gpio_pull_t  pull;
} gpio_config_t;

void gpio_clock_enable(GPIO_TypeDef *port);
void gpio_init(GPIO_TypeDef *port, const gpio_config_t *cfg);
void gpio_write(GPIO_TypeDef *port, uint8_t pin, bool high);
void gpio_toggle(GPIO_TypeDef *port, uint8_t pin);
bool gpio_read(const GPIO_TypeDef *port, uint8_t pin);

#endif /* GPIO_H */