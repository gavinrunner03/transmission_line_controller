#ifndef MAIN_H
#define MAIN_H
#include <stm32f1xx.h>

uint8_t GPIO_INIT(void);
uint8_t HAL_SETUP(void);
uint8_t MOVE_SERVO(uint8_t distance, uint8_t smoothing);
uint8_t SYSTICK_INIT();
float POLL_TPS(void);

#endif