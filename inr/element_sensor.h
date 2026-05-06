#ifndef ELEMENT_SENSOR_H
#define ELEMENT_SENSOR_H
#include "stm32f1xx_hal.h"
#include "servo_driver.h"
typedef struct {
  servo_data barrier_servo; // Khai báo t? struct b?n dã vi?t
  uint8_t slot_status[3];
  uint8_t total_occupied;
	GPIO_TypeDef* slot_port;
	GPIO_TypeDef* gate_port;
	uint8_t	enter_pin;
	uint8_t exit_pin;
} parking_driver_t;

void sensor_driver_init(parking_driver_t* driver);
void update_parking_sensor(parking_driver_t* driver);
uint8_t gate_entry_status(parking_driver_t* driver);
uint8_t gate_exit_status(parking_driver_t* driver);
#endif
