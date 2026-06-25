#include "stm32f1xx_hal.h"

TIM_HandleTypeDef htim3;

volatile uint16_t servo_us = 2500;   // change this in debugger

void gpio_pwm_init(void);
void timer3_init(void);
void servo_set_us(uint16_t us);

int main(void)
{
    HAL_Init();

    gpio_pwm_init();
    timer3_init();

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

    while (1)
    {
        servo_set_us(servo_us);
    }
}

void gpio_pwm_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio.Pin = GPIO_PIN_6;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &gpio);
}

void timer3_init(void)
{
    TIM_OC_InitTypeDef pwm = {0};

    __HAL_RCC_TIM3_CLK_ENABLE();

    /*
     * Stock clock = 8 MHz.
     * 8 MHz / 8 = 1 MHz timer count.
     * 1 count = 1 us.
     */
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 8 - 1;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 20000 - 1;   // 20 ms = 50 Hz
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

    HAL_TIM_PWM_Init(&htim3);

    pwm.OCMode = TIM_OCMODE_PWM1;
    pwm.Pulse = 1500;
    pwm.OCPolarity = TIM_OCPOLARITY_HIGH;
    pwm.OCFastMode = TIM_OCFAST_DISABLE;

    HAL_TIM_PWM_ConfigChannel(&htim3, &pwm, TIM_CHANNEL_1);
}

void servo_set_us(uint16_t us)
{
    if (us < 500)  us = 500;
    if (us > 2500) us = 2500;

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, us);
}