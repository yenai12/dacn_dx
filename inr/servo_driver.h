#ifndef SERVO_DRIVE_H
#define SERVO_DRIVE_H
#include "stm32f1xx_hal.h"

#define servo_gate_close 0
#define servo_gate_open 90

typedef struct {
    TIM_HandleTypeDef* htim;
    uint32_t channel; 
} servo_data;

void servo_drive_init(TIM_HandleTypeDef* htim, uint32_t channel, servo_data* servo_d);
void servo_set_angle(uint8_t angle, servo_data* servo_d);
long map(long x, long in_min, long in_max, long out_min, long out_max);
#endif
