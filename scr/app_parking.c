#include "app_parking.h"
#include "lcd.h"
#include <string.h>

// Khai báo các d?i tu?ng ngo?i vi t? main.c
extern RFID_t my_rfid;
extern parking_driver_t parking_drv;
extern UART_HandleTypeDef huart1;
extern I2C_HandleTypeDef hi2c1;

app_parking_t app = {.state = STATE_IDLE, .card_count = 0};

void Terminal_Print(char *msg) {
    HAL_UART_Transmit(&huart1, (uint8_t*)msg, strlen(msg), 100);
}

void app_parking_init(void) {
    app.state = STATE_IDLE;
    lcd_init(&hi2c1);
    Terminal_Print("Parking System Initialized...\r\n");
}

void app_parking_handle(void) {
    update_parking_sensor(&parking_drv);

    switch (app.state) {
        case STATE_IDLE:
            lcd_display_slots(parking_drv.slot_status, 3 - parking_drv.total_occupied);
            
            // Nh?n nút h?c th? (Ví d? chân PB10 n?i nút nh?n)
            if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10) == GPIO_PIN_RESET) {
                app.state = STATE_LEARNING;
                app.timer = HAL_GetTick();
                lcd_clear();
                lcd_goto_xy(0,0); lcd_send_string(" MODE: LEARNING ");
                Terminal_Print("Learning Mode Active...\r\n");
            }

            // Có xe d?i + Quét th? RFID
            if (gate_entry_status(&parking_drv) && RFID_CheckCard(&my_rfid)) {
                int authorized = 0;
                for(int i = 0; i < app.card_count; i++) {
                    if(memcmp(my_rfid.uid, app.whitelist[i], 5) == 0) authorized = 1;
                }
                
                if (authorized) {
                    if (parking_drv.total_occupied < 3) {
                        app.state = STATE_GATE_OPEN;
                        app.timer = HAL_GetTick();
                        servo_set_angle(servo_gate_open, &parking_drv.barrier_servo);
                        lcd_clear();
                        lcd_goto_xy(0,0); lcd_send_string(" ACCESS GRANTED ");
                        Terminal_Print("Open Gate: Welcome!\r\n");
                    } else {
                        app.state = STATE_FULL_ALARM;
                    }
                } else {
                    Terminal_Print("Unknown Card!\r\n");
                }
            }
            break;

        case STATE_LEARNING:
            if (RFID_CheckCard(&my_rfid)) {
                if (app.card_count < MAX_ALLOWED_CARDS) {
                    memcpy(app.whitelist[app.card_count++], my_rfid.uid, 5);
                    Terminal_Print("Card Saved Success!\r\n");
                }
                app.state = STATE_IDLE;
            }
            if (HAL_GetTick() - app.timer > LEARN_TIMEOUT) {
                app.state = STATE_IDLE;
                Terminal_Print("Learning Timeout!\r\n");
            }
            break;

        case STATE_GATE_OPEN:
            // Gi? Barie m? trong 3 giây
            if (HAL_GetTick() - app.timer > GATE_OPEN_TIME) {
                servo_set_angle(servo_gate_close, &parking_drv.barrier_servo);
                app.state = STATE_IDLE;
            }
            break;

        case STATE_FULL_ALARM:
            lcd_display_full();
            if (!gate_entry_status(&parking_drv)) {
                app.state = STATE_IDLE;
            }
            break;
    }
}
