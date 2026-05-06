#include "rfid_hand.h"

void RFID_Init(RFID_t* rfid, SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_p, uint16_t cs_pin, GPIO_TypeDef* rst_p, uint16_t rst_pin) {
    rfid->hspi = hspi;
    rfid->CS_Port = cs_p; rfid->CS_Pin = cs_pin;
    rfid->RST_Port = rst_p; rfid->RST_Pin = rst_pin;

    // 1. C?p ngu?n và ch?n chip
    HAL_GPIO_WritePin(rfid->CS_Port, rfid->CS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(rfid->RST_Port, rfid->RST_Pin, GPIO_PIN_SET);

    // 2. Ép Soft Reset và ch? chip kh?i d?ng
    RFID_WriteReg(rfid, CommandReg, 0x0F); 
    HAL_Delay(50); // B?T BU?C PH?I LÀ HAL_Delay ? ÐÂY!

    // 3. C?u hình Timer
    RFID_WriteReg(rfid, TModeReg, 0x8D);
    RFID_WriteReg(rfid, TPrescalerReg, 0x3E);
    RFID_WriteReg(rfid, TReloadRegL, 30);
    RFID_WriteReg(rfid, TReloadRegH, 0);
    
    // 4. B?t Anten và Kích công su?t thu phát t?i da
    RFID_WriteReg(rfid, TxControlReg, 0x03); 
    RFID_WriteReg(rfid, RFCfgReg, 0x70);
}

void RFID_WriteReg(RFID_t* rfid, uint8_t addr, uint8_t val) {
    uint8_t data[2] = {(addr << 1) & 0x7E, val};
    HAL_GPIO_WritePin(rfid->CS_Port, rfid->CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(rfid->hspi, data, 2, 10);
    HAL_GPIO_WritePin(rfid->CS_Port, rfid->CS_Pin, GPIO_PIN_SET);
}

uint8_t RFID_ReadReg(RFID_t* rfid, uint8_t addr) {
    uint8_t val;
    uint8_t addr_byte = ((addr << 1) & 0x7E) | 0x80;
    HAL_GPIO_WritePin(rfid->CS_Port, rfid->CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(rfid->hspi, &addr_byte, 1, 10);
    HAL_SPI_Receive(rfid->hspi, &val, 1, 10);
    HAL_GPIO_WritePin(rfid->CS_Port, rfid->CS_Pin, GPIO_PIN_SET);
    return val;
}

uint8_t RFID_CheckCard(RFID_t* rfid) {
    uint8_t i;
    
    // --- BU?C 1: ÐÁNH TH?C TH? ---
    RFID_WriteReg(rfid, BitFramingReg, 0x07); 
    RFID_WriteReg(rfid, FIFOLevelReg, 0x80); // Xóa s?ch kho FIFO
    RFID_WriteReg(rfid, FIFODataReg, 0x26);  // L?nh REQA
    RFID_WriteReg(rfid, CommandReg, 0x0C);   // Th?c thi l?nh Transceive
    RFID_WriteReg(rfid, BitFramingReg, 0x87); // B?t d?u phát sóng
    
    // Ép STM32 d?ng l?i h?n 5 mili-giây d? chip Clone 0x18 t? t? x? lý
    HAL_Delay(5); 
    
    // M? kho FIFO ra ki?m tra xem có d? li?u không
    if (RFID_ReadReg(rfid, FIFOLevelReg) >= 2) { 
        
        // --- BU?C 2: Ð?C MÃ UID C?A TH? ---
        RFID_WriteReg(rfid, BitFramingReg, 0x00); 
        RFID_WriteReg(rfid, FIFOLevelReg, 0x80); // Xóa kho FIFO l?n n?a
        RFID_WriteReg(rfid, FIFODataReg, 0x93);  // L?nh AntiColl
        RFID_WriteReg(rfid, FIFODataReg, 0x20); 
        RFID_WriteReg(rfid, CommandReg, 0x0C);   
        RFID_WriteReg(rfid, BitFramingReg, 0x80); 
        
        // L?i ép STM32 ch? thêm 5 mili-giây cho th? g?i d? 5 byte v?
        HAL_Delay(5); 
        
        // Ki?m tra xem kho FIFO dã nh?n d? 5 byte chua
        if (RFID_ReadReg(rfid, FIFOLevelReg) >= 5) {
            for (i = 0; i < 5; i++) {
                rfid->uid[i] = RFID_ReadReg(rfid, FIFODataReg); 
            }
            return 1; // THÀNH CÔNG!
        }
    }
    return 0; // Th?t b?i
}
