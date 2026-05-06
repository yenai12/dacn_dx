#ifndef APP_PARKING_H
#define APP_PARKING_H

#include "stm32f1xx_hal.h"
#include "rfid_hand.h"
#include "element_sensor.h"

// --- C?u hình h? th?ng ---
#define MAX_ALLOWED_CARDS  5    
#define UID_SIZE           5   
#define GATE_OPEN_TIME     3000 
#define LEARN_TIMEOUT      10000 

// --- Các tr?ng thái c?a bãi xe ---
typedef enum {
    STATE_IDLE,         
    STATE_LEARNING,     
    STATE_GATE_OPEN,   
    STATE_FULL_ALARM    
} parking_state_t;

// --- C?u trúc d? li?u qu?n lý App ---
typedef struct {
    parking_state_t state;              
    uint8_t  whitelist[MAX_ALLOWED_CARDS][UID_SIZE]; 
    uint8_t  card_count;                
    uint32_t timer;                     
} app_parking_t;
void app_parking_init(void);

void app_parking_handle(void);

void Terminal_Print(char *msg);

#endif 
