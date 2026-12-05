#include "gpio.h"

void gpio_clock_enable(GPIO_TypeDef *port) {
    if (port == GPIOA) {
        RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    } else if (port == GPIOB) {
        RCC->IOPENR |= RCC_IOPENR_GPIOBEN;
    }
}

void gpio_init(GPIO_TypeDef *port, const gpio_config_t *cfg) {
    if ((port == 0) || (cfg == 0) || (cfg->pin > 15U)) {
        return;
    }

    uint32_t pin   = cfg->pin;
    uint32_t shift = pin * 2U;

    /* 1. Mode (MODER: 2 bits/pin) */
    port->MODER &= ~(0x3U << shift);
    port->MODER |=  (((uint32_t)cfg->mode & 0x3U) << shift);

    /* 2. Output type (OTYPER: 1 bit/pin) */
    port->OTYPER &= ~(0x1U << pin);
    port->OTYPER |=  (((uint32_t)cfg->otype & 0x1U) << pin);

    /* 3. Output speed (OSPEEDR: 2 bits/pin) */
    port->OSPEEDR &= ~(0x3U << shift);
    port->OSPEEDR |=  (((uint32_t)cfg->speed & 0x3U) << shift);

    /* 4. Pull-up / Pull-down (PUPDR: 2 bits/pin) */
    port->PUPDR &= ~(0x3U << shift);
    port->PUPDR |=  (((uint32_t)cfg->pull & 0x3U) << shift);
}

void gpio_write(GPIO_TypeDef *port, uint8_t pin, bool high) {
    if ((port == 0) || (pin > 15U)) {
        return;
    }

    if (high) {
        port->BSRR = (0x1U << pin);        /* Set bit */
    } else {
        port->BSRR = (0x1U << (pin + 16U)); /* Reset bit */
    }
}

void gpio_toggle(GPIO_TypeDef *port, uint8_t pin) {
    if ((port == 0) || (pin > 15U)) {
        return;
    }

    if ((port->ODR & (0x1U << pin)) != 0U) {
        port->BSRR = (0x1U << (pin + 16U)); /* Currently high -> Reset */
    } else {
        port->BSRR = (0x1U << pin);         /* Currently low -> Set */
    }
}

bool gpio_read(const GPIO_TypeDef *port, uint8_t pin) {
    if ((port == 0) || (pin > 15U)) {
        return false;
    }

    return ((port->IDR & (0x1U << pin)) != 0U);
}