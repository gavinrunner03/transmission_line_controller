#include "stm32f1xx_hal.h"

TIM_HandleTypeDef htim3;
ADC_HandleTypeDef hadc1;

volatile uint16_t servo_us = 1500;   // change this in debugger
volatile uint16_t adc_read = 0;

void gpio_pwm_init(void);
void timer3_init(void);
void servo_set_us(uint16_t us);
void adc1_init(void);
int main(void)
{
    HAL_Init();

    gpio_pwm_init();
    timer3_init();

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    adc1_init();
    while (1)
    {
        servo_us = 500 + (((uint32_t)adc_read * 2000) / 4095);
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

void adc1_init(void)
{
    GPIO_InitTypeDef gpio = {0};
    ADC_ChannelConfTypeDef channel = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_ADC1_CLK_ENABLE();

    /* PA0 = ADC1_IN0 */
    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_ANALOG;
    HAL_GPIO_Init(GPIOA, &gpio);

    hadc1.Instance = ADC1;
    hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
    hadc1.Init.ContinuousConvMode = ENABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
    HAL_ADC_Init(&hadc1);

    channel.Channel = ADC_CHANNEL_0;
    channel.Rank = ADC_REGULAR_RANK_1;
    channel.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
    HAL_ADC_ConfigChannel(&hadc1, &channel);

    HAL_ADCEx_Calibration_Start(&hadc1);

    HAL_NVIC_SetPriority(ADC1_2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(ADC1_2_IRQn);

    HAL_ADC_Start_IT(&hadc1);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance == ADC1)
    {
        adc_read = HAL_ADC_GetValue(hadc);
    }
}

void ADC1_2_IRQHandler(void)
{
    HAL_ADC_IRQHandler(&hadc1);
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}