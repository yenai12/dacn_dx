#ifndef RFID_HAND_H
#define RFID_HAND_H

#include "stm32f1xx_hal.h"

// --- CÁC THANH GHI CO B?N C?A RC522 ---
#define CommandReg    0x01
#define FIFODataReg   0x09
#define FIFOLevelReg  0x0A
#define BitFramingReg 0x0D
#define TxControlReg  0x14
#define RFCfgReg      0x26
#define TModeReg      0x2A
#define TPrescalerReg 0x2B
#define TReloadRegH   0x2C
#define TReloadRegL   0x2D

// --- C?U TRÚC Ð?I TU?NG ---
typedef struct {
    SPI_HandleTypeDef* hspi;
    GPIO_TypeDef* CS_Port;
    uint16_t           CS_Pin;
    GPIO_TypeDef* RST_Port;
    uint16_t           RST_Pin;
    uint8_t            uid[5];
} RFID_t;

// --- KHAI BÁO HÀM ---
void RFID_Init(RFID_t* rfid, SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_p, uint16_t cs_pin, GPIO_TypeDef* rst_p, uint16_t rst_pin);
void RFID_WriteReg(RFID_t* rfid, uint8_t addr, uint8_t val);
uint8_t RFID_ReadReg(RFID_t* rfid, uint8_t addr);
uint8_t RFID_CheckCard(RFID_t* rfid); 

#endif
