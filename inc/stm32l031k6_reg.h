#ifndef STM32L031K6_REGS_H
#define STM32L031K6_REGS_H

#include <stdint.h>

#ifndef __IO
#define __IO volatile
#endif

/* Base Addresses (STM32L031K6) */
#define RCC_BASE    0x40021000UL
#define GPIOA_BASE  0x50000000UL
#define GPIOB_BASE  0x50000400UL

/* RCC Register Map (Subset for I/O Clock) */
typedef struct {
    __IO uint32_t CR;        /* Offset 0x00 */
    __IO uint32_t ICSCR;     /* Offset 0x04 */
    __IO uint32_t CRRCR;     /* Offset 0x08 */
    __IO uint32_t CFGR;      /* Offset 0x0C */
    __IO uint32_t CIER;      /* Offset 0x10 */
    __IO uint32_t CIFR;      /* Offset 0x14 */
    __IO uint32_t CICR;      /* Offset 0x18 */
    __IO uint32_t IOPRSTR;   /* Offset 0x1C */
    __IO uint32_t AHBRSTR;   /* Offset 0x20 */
    __IO uint32_t APB2RSTR;  /* Offset 0x24 */
    __IO uint32_t APB1RSTR;  /* Offset 0x28 */
    __IO uint32_t IOPENR;    /* Offset 0x2C */
} RCC_TypeDef;

/* GPIO Register Map */
typedef struct {
    __IO uint32_t MODER;     /* Offset 0x00 */
    __IO uint32_t OTYPER;    /* Offset 0x04 */
    __IO uint32_t OSPEEDR;   /* Offset 0x08 */
    __IO uint32_t PUPDR;     /* Offset 0x0C */
    __IO uint32_t IDR;       /* Offset 0x10 */
    __IO uint32_t ODR;       /* Offset 0x14 */
    __IO uint32_t BSRR;      /* Offset 0x18 */
    __IO uint32_t LCKR;      /* Offset 0x1C */
    __IO uint32_t AFR[2];    /* Offset 0x20 - 0x24 */
    __IO uint32_t BRR;       /* Offset 0x28 */
} GPIO_TypeDef;

/* Peripheral Pointers */
#define RCC    ((RCC_TypeDef  *) RCC_BASE)
#define GPIOA  ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB  ((GPIO_TypeDef *) GPIOB_BASE)

/* RCC_IOPENR Bit Masks */
#define RCC_IOPENR_GPIOAEN  (1U << 0)
#define RCC_IOPENR_GPIOBEN  (1U << 1)

#endif /* STM32L031K6_REGS_H */