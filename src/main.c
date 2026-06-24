#include "stm32f1xx.h"

/* Debug variables for PlatformIO watch window */
volatile uint32_t debug_main_alive = 0;
volatile uint32_t debug_loop_count = 0;
volatile uint32_t debug_fault_code = 0;
volatile uint32_t debug_icsr = 0;
volatile uint32_t debug_cfsr = 0;
volatile uint32_t debug_hfsr = 0;

static void delay(volatile uint32_t count)
{
    while (count--)
    {
        __NOP();
    }
}

void HardFault_Handler(void)
{
    debug_fault_code = 1;
    debug_icsr = SCB->ICSR;
    debug_cfsr = SCB->CFSR;
    debug_hfsr = SCB->HFSR;

    while (1)
    {
        /* Stay here for debugger */
    }
}

void NMI_Handler(void)
{
    debug_fault_code = 2;

    while (1)
    {
        /* Stay here for debugger */
    }
}

void SysTick_Handler(void)
{
    debug_fault_code = 3;

    while (1)
    {
        /* Stay here for debugger */
    }
}

int main(void)
{
    __disable_irq();

    debug_main_alive = 1;

    /* Enable GPIOC clock */
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    /*
     * Configure PC13 as output push-pull, 2 MHz.
     * PC13 is CRH bits 23:20.
     */
    GPIOC->CRH &= ~(0xFU << 20);
    GPIOC->CRH |=  (0x2U << 20);

    while (1)
    {
        debug_loop_count++;

        GPIOC->BRR = GPIO_BRR_BR13;      /* LED ON, usually active-low */
        delay(4000000);

        GPIOC->BSRR = GPIO_BSRR_BS13;    /* LED OFF */
        delay(4000000);
    }
}