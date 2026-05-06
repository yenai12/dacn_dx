#ifndef RC522_H
#define RC522_H

#include "stm32f1xx_hal.h" // Nh? d?i thành f4xx n?u dùng chip dòng F4

// --- Ð?NH NGHIA CHÂN C?M (S?a l?i cho kh?p v?i main.c c?a b?n) ---
extern SPI_HandleTypeDef hspi1;
#define RC522_SPI &hspi1
#define RC522_CS_PORT GPIOB
#define RC522_CS_PIN  GPIO_PIN_0
#define RC522_RST_PORT GPIOB
#define RC522_RST_PIN  GPIO_PIN_1

// --- TR?NG THÁI TR? V? ---
#define MI_OK       0
#define MI_NOTAGERR 1
#define MI_ERR      2

// --- L?NH ÐI?U KHI?N TH? ---
#define PICC_REQIDL    0x26   // Tìm th? ? tr?ng thái ch?
#define PICC_AUTHENT1A 0x60   // Xác th?c Key A
#define PICC_AUTHENT1B 0x61   // Xác th?c Key B

// --- THANH GHI RC522 ---
#define CommandReg      0x01
#define ComIEnReg       0x02
#define DivlEnReg       0x03
#define ComIrqReg       0x04
#define DivIrqReg       0x05
#define ErrorReg        0x06
#define Status1Reg      0x07
#define Status2Reg      0x08
#define FIFODataReg     0x09
#define FIFOLevelReg    0x0A
#define WaterLevelReg   0x0B
#define ControlReg      0x0C
#define BitFramingReg   0x0D
#define CollReg         0x0E
#define ModeReg         0x11
#define TxModeReg       0x12
#define RxModeReg       0x13
#define TxControlReg    0x14
#define TxAutoReg       0x15
#define TxSelReg        0x16
#define RxSelReg        0x17
#define RxThresholdReg  0x18
#define DemodReg        0x19
#define MifareReg       0x1C
#define CRCResultRegM   0x21
#define CRCResultRegL   0x22
#define RFCfgReg        0x26
#define GsNReg          0x27
#define CWGsPReg        0x28
#define ModGsPReg       0x29
#define TModeReg        0x2A
#define TPrescalerReg   0x2B
#define TReloadRegH     0x2C
#define TReloadRegL     0x2D
#define TCounterValueRegH 0x2E
#define TCounterValueRegL 0x2F

// --- KHAI BÁO HÀM ---
void TM_MFRC522_Init(void);
uint8_t TM_MFRC522_Check(uint8_t* id);
uint8_t TM_MFRC522_Compare(uint8_t* CardID, uint8_t* CompareID);
void TM_MFRC522_WriteRegister(uint8_t addr, uint8_t val);
uint8_t TM_MFRC522_ReadRegister(uint8_t addr);
void TM_MFRC522_SetBitMask(uint8_t reg, uint8_t mask);
void TM_MFRC522_ClearBitMask(uint8_t reg, uint8_t mask);
void TM_MFRC522_AntennaOn(void);
void TM_MFRC522_AntennaOff(void);
void TM_MFRC522_Reset(void);
uint8_t TM_MFRC522_Request(uint8_t reqMode, uint8_t* TagType);
uint8_t TM_MFRC522_ToCard(uint8_t command, uint8_t* sendData, uint8_t sendLen, uint8_t* backData, uint16_t* backLen);
uint8_t TM_MFRC522_Anticoll(uint8_t* serNum);
void TM_MFRC522_CalculateCRC(uint8_t* pIndata, uint8_t len, uint8_t* pOutData);
uint8_t TM_MFRC522_SelectTag(uint8_t* serNum);
uint8_t TM_MFRC522_Auth(uint8_t authMode, uint8_t BlockAddr, uint8_t* Sectorkey, uint8_t* serNum);
uint8_t TM_MFRC522_Read(uint8_t blockAddr, uint8_t* recvData);
uint8_t TM_MFRC522_Write(uint8_t blockAddr, uint8_t* writeData);
void TM_MFRC522_Halt(void);

#endif
