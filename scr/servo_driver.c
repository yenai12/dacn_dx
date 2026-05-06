#include "servo_driver.h"
void servo_drive_init(TIM_HandleTypeDef* htim, uint32_t channel, servo_data* servo_d) {
    servo_d->htim = htim;
    servo_d->channel = channel;
    HAL_TIM_PWM_Start(servo_d->htim, servo_d->channel);
}

void servo_set_angle(uint8_t angle, servo_data* servo_d) {
    uint32_t pulse = map(angle, 0, 180, 500, 2500); // PWM 50Hz: 0.5ms - 2.5ms
    __HAL_TIM_SET_COMPARE(servo_d->htim, servo_d->channel, pulse);
}

long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
