#include <stdint.h>

extern int main(void);

/* สัญลักษณ์จาก Linker Script */
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Default handler สำหรับ interrupt ที่ยังไม่ได้ใช้งาน */
void Default_Handler(void) {
    while (1) {
        __asm__ volatile ("nop");
    }
}

/* ประกาศ weak alias ให้ override ได้ในไฟล์อื่น */
void Reset_Handler(void);
void NMI_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)      __attribute__((weak, alias("Default_Handler")));

/* Peripheral IRQ Handlers ตามลำดับ Vector ของ STM32L031x6 (RM0377) */
void WWDG_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void RTC_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void RCC_CRS_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void EXTI0_1_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void EXTI2_3_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void EXTI4_15_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel2_3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel4_5_6_7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1_COMP_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void LPTIM1_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM21_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void TIM22_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void I2C1_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void LPUART1_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));

/* ชนิดข้อมูลสำหรับ entry ใน Vector Table (รองรับทั้ง pointer ของ stack และ function pointer) */
typedef void (*isr_vector_t)(void);

__attribute__((section(".isr_vector"), used))
const isr_vector_t vector_table[] = {
    (isr_vector_t)(uintptr_t)&_estack, /* 0x00: Initial Main Stack Pointer (MSP) */
    Reset_Handler,                     /* 0x04: Reset Handler (Thumb bit ตั้งให้อัตโนมัติโดย linker) */
    NMI_Handler,                       /* 0x08: NMI */
    HardFault_Handler,                 /* 0x0C: HardFault */
    0, 0, 0, 0, 0, 0, 0,               /* 0x10 - 0x28: Reserved บน Cortex-M0+ */
    SVC_Handler,                       /* 0x2C: SVCall */
    0, 0,                              /* 0x30 - 0x34: Reserved */
    PendSV_Handler,                    /* 0x38: PendSV */
    SysTick_Handler,                   /* 0x3C: SysTick */

    /* External Interrupts (IRQ0 - IRQ29 ตามตาราง NVIC ของ STM32L031) */
    WWDG_IRQHandler,                   /* IRQ 0  */
    PVD_IRQHandler,                    /* IRQ 1  */
    RTC_IRQHandler,                    /* IRQ 2  */
    FLASH_IRQHandler,                  /* IRQ 3  */
    RCC_CRS_IRQHandler,                /* IRQ 4  */
    EXTI0_1_IRQHandler,                /* IRQ 5  */
    EXTI2_3_IRQHandler,                /* IRQ 6  */
    EXTI4_15_IRQHandler,               /* IRQ 7  */
    0,                                 /* IRQ 8  */
    DMA1_Channel1_IRQHandler,          /* IRQ 9  */
    DMA1_Channel2_3_IRQHandler,        /* IRQ 10 */
    DMA1_Channel4_5_6_7_IRQHandler,    /* IRQ 11 */
    ADC1_COMP_IRQHandler,              /* IRQ 12 */
    LPTIM1_IRQHandler,                 /* IRQ 13 */
    0,                                 /* IRQ 14 */
    TIM2_IRQHandler,                   /* IRQ 15 */
    0, 0, 0, 0,                        /* IRQ 16 - 19 */
    TIM21_IRQHandler,                  /* IRQ 20 */
    0,                                 /* IRQ 21 */
    TIM22_IRQHandler,                  /* IRQ 22 */
    0,                                 /* IRQ 23 */
    I2C1_IRQHandler,                   /* IRQ 24 */
    0,                                 /* IRQ 25 */
    SPI1_IRQHandler,                   /* IRQ 26 */
    0, 0,                              /* IRQ 27 - 28 */
    USART2_IRQHandler,                 /* IRQ 29 */
    0,                                 /* IRQ 30 */
    LPUART1_IRQHandler                 /* IRQ 31 */
};

void Reset_Handler(void) {
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    /* 1. Copy .data จาก Flash ไปยัง SRAM */
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 2. เคลียร์ .bss ใน SRAM ให้เป็น 0 */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0U;
    }

    /* 3. เข้าสู่โปรแกรมหลัก */
    (void)main();

    /* หาก main() return ให้วนลูปค้างไว้ */
    while (1) {
        __asm__ volatile ("nop");
    }
}