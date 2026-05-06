#include "element_sensor.h"

void sensor_driver_init(parking_driver_t* driver) {
    driver->total_occupied = 0;
    for(int i = 0; i < 3; i++) driver->slot_status[i] = 0;
}

void update_parking_sensor(parking_driver_t* driver) {
    uint8_t count = 0;
    for(int i = 0; i < 3; i++) {
        if(HAL_GPIO_ReadPin(driver->slot_port, (uint16_t)(GPIO_PIN_4 << i)) == GPIO_PIN_RESET) {
            driver->slot_status[i] = 1; // Có xe (M?c th?p là Active)
            count++;
        } else {
            driver->slot_status[i] = 0;
        }
    }
    driver->total_occupied = count;
}

uint8_t gate_entry_status(parking_driver_t* driver) {
    return (HAL_GPIO_ReadPin(driver->gate_port, (uint16_t)(1 << driver->enter_pin)) == GPIO_PIN_RESET);
}

uint8_t gate_exit_status(parking_driver_t* driver) {
    return (HAL_GPIO_ReadPin(driver->gate_port, (uint16_t)(1 << driver->exit_pin)) == GPIO_PIN_RESET);
}
