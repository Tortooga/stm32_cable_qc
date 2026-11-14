#include <stdint.h>
#include <stdbool.h>

extern uint32_t _sbss;
extern uint32_t _ebss;

extern uint32_t _sdata_vma;
extern uint32_t _edata_vma;

extern uint32_t _sdata_lma;
extern uint32_t _edata_lma;

extern uint32_t _estack;

void main(void);

void Default_Handler(void)
{
    while (true)
    {

    }
}

void Reset_Handler(void)
{
    /* Sections are aligned to 4 bytes, so it is safe to copy in chunks of 32 bits. */

    // Copying initialised static/global variables from FLASH to SRAM
    for (
        uint32_t *lma_p = &_sdata_lma, *vma_p = &_sdata_vma;
        lma_p < &_edata_lma;
        lma_p++, vma_p++
    )
    {
        *vma_p = *lma_p;
    }

    // Zero initialising uninitialised static/global variables in SRAM
    for (
        uint32_t *p = &_sbss;
        p < &_ebss;
        p++
    )
    {
        *p = 0;
    }

    // Calling entry point.
    main();

    // Infinite loop in case main exits
    while (true);
}

__attribute__((section(".isr_vector"), aligned(256)))
const uintptr_t vector_table[] =
{
    [0]  = (uintptr_t)&_estack,             // Stack Pointer
    [1]  = (uintptr_t)Reset_Handler,        // Reset
    [2]  = (uintptr_t)Default_Handler,      // NMI
    [3]  = (uintptr_t)Default_Handler,      // HardFault
    [4]  = (uintptr_t)Default_Handler,      // MemManage
    [5]  = (uintptr_t)Default_Handler,      // BusFault
    [6]  = (uintptr_t)Default_Handler,      // UsageFault
    [7]  = (uintptr_t)Default_Handler,      // Reserved
    [8]  = (uintptr_t)Default_Handler,      // Reserved
    [9]  = (uintptr_t)Default_Handler,      // Reserved
    [10] = (uintptr_t)Default_Handler,      // Reserved
    [11] = (uintptr_t)Default_Handler,      // SVCall
    [12] = (uintptr_t)Default_Handler,      // Debug Monitor
    [13] = (uintptr_t)Default_Handler,      // Reserved
    [14] = (uintptr_t)Default_Handler,      // PendSV
    [15] = (uintptr_t)Default_Handler,      // SysTick

    [16] = (uintptr_t)Default_Handler,      // WWDG
    [17] = (uintptr_t)Default_Handler,      // PVD
    [18] = (uintptr_t)Default_Handler,      // TAMPER
    [19] = (uintptr_t)Default_Handler,      // RTC
    [20] = (uintptr_t)Default_Handler,      // FLASH
    [21] = (uintptr_t)Default_Handler,      // RCC
    [22] = (uintptr_t)Default_Handler,      // EXTI0
    [23] = (uintptr_t)Default_Handler,      // EXTI1
    [24] = (uintptr_t)Default_Handler,      // EXTI2
    [25] = (uintptr_t)Default_Handler,      // EXTI3
    [26] = (uintptr_t)Default_Handler,      // EXTI4
    [27] = (uintptr_t)Default_Handler,      // DMA1_Channel1
    [28] = (uintptr_t)Default_Handler,      // DMA1_Channel2
    [29] = (uintptr_t)Default_Handler,      // DMA1_Channel3
    [30] = (uintptr_t)Default_Handler,      // DMA1_Channel4
    [31] = (uintptr_t)Default_Handler,      // DMA1_Channel5
    [32] = (uintptr_t)Default_Handler,      // DMA1_Channel6
    [33] = (uintptr_t)Default_Handler,      // DMA1_Channel7
    [34] = (uintptr_t)Default_Handler,      // ADC1_2
    [35] = (uintptr_t)Default_Handler,      // USB_HP_CAN_TX
    [36] = (uintptr_t)Default_Handler,      // USB_LP_CAN_RX0
    [37] = (uintptr_t)Default_Handler,      // CAN_RX1
    [38] = (uintptr_t)Default_Handler,      // CAN_SCE
    [39] = (uintptr_t)Default_Handler,      // EXTI9_5
    [40] = (uintptr_t)Default_Handler,      // TIM1_BRK
    [41] = (uintptr_t)Default_Handler,      // TIM1_UP
    [42] = (uintptr_t)Default_Handler,      // TIM1_TRG_COM
    [43] = (uintptr_t)Default_Handler,      // TIM1_CC
    [44] = (uintptr_t)Default_Handler,      // TIM2
    [45] = (uintptr_t)Default_Handler,      // TIM3
    [46] = (uintptr_t)Default_Handler,      // TIM4
    [47] = (uintptr_t)Default_Handler,      // I2C1_EV
    [48] = (uintptr_t)Default_Handler,      // I2C1_ER
    [49] = (uintptr_t)Default_Handler,      // I2C2_EV
    [50] = (uintptr_t)Default_Handler,      // I2C2_ER
    [51] = (uintptr_t)Default_Handler,      // SPI1
    [52] = (uintptr_t)Default_Handler,      // SPI2
    [53] = (uintptr_t)Default_Handler,      // USART1
    [54] = (uintptr_t)Default_Handler,      // USART2
    [55] = (uintptr_t)Default_Handler,      // USART3
    [56] = (uintptr_t)Default_Handler,      // EXTI15_10
    [57] = (uintptr_t)Default_Handler       // RTCAlarm
};