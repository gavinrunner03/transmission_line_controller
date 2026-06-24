#ifndef MAIN_H
#define MAIN_H
#include <stm32f1xx.h>

#define SERVO_MIN_US     1000 /* Servo MIN PWM in microseconds */
#define SERVO_MAX_US     2000 /* Servo MAX PWM in microseconds */

#define ADC_MIN          0 /* Minimum ADC value indicating 0V TPS */
#define ADC_MAX          4095 /* Maximum ADC value indicating 3.3V TPS */

#define CABLE_TRAVEL_IN  2.0f

/*  PINS 
 *  Analog TPS input: PA0  | (ADC1_IN0)
 *  Servo Signal:     PA6  | (TIM3_CH1 PWM)
 *  UART TX:          PA9  | USART1_TX
 *  UART RX:          PA10 | (USART1_RX)
 *  SWDIO:            PA13 | (Debug Programming)
 *  SWCLK             PA14 | (Debug Programming)
*/
uint8_t GPIO_INIT(void);
uint8_t HAL_SETUP(void);
uint8_t MOVE_SERVO(uint8_t distance, uint8_t smoothing);
uint8_t SYSTICK_INIT();
float POLL_TPS(void);

uint8_t GPIO_INIT(void){

}
uint8_t HAL_SETUP(void){

}
uint8_t MOVE_SERVO(uint8_t distance, uint8_t smoothing){

}
uint8_t SYSTICK_INIT(){

}
float POLL_TPS(void){

}

#endif