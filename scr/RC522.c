#include "RC522.h"

// --- Giao ti?p SPI co b?n ---
void TM_MFRC522_WriteRegister(uint8_t addr, uint8_t val) {
    uint8_t data[2];
    data[0] = (addr << 1) & 0x7E;
    data[1] = val;
    HAL_GPIO_WritePin(RC522_CS_PORT, RC522_CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_Transmit(RC522_SPI, data, 2, 100);
    HAL_GPIO_WritePin(RC522_CS_PORT, RC522_CS_PIN, GPIO_PIN_SET);
}

uint8_t TM_MFRC522_ReadRegister(uint8_t addr) {
    uint8_t txData[2];
    uint8_t rxData[2];
    txData[0] = ((addr << 1) & 0x7E) | 0x80;
    txData[1] = 0x00;
    HAL_GPIO_WritePin(RC522_CS_PORT, RC522_CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(RC522_SPI, txData, rxData, 2, 100);
    HAL_GPIO_WritePin(RC522_CS_PORT, RC522_CS_PIN, GPIO_PIN_SET);
    return rxData[1];
}

void TM_MFRC522_SetBitMask(uint8_t reg, uint8_t mask) {
    TM_MFRC522_WriteRegister(reg, TM_MFRC522_ReadRegister(reg) | mask);
}

void TM_MFRC522_ClearBitMask(uint8_t reg, uint8_t mask) {
    TM_MFRC522_WriteRegister(reg, TM_MFRC522_ReadRegister(reg) & (~mask));
}

void TM_MFRC522_AntennaOn(void) {
    uint8_t temp = TM_MFRC522_ReadRegister(TxControlReg);
    if (!(temp & 0x03)) TM_MFRC522_SetBitMask(TxControlReg, 0x03);
}

void TM_MFRC522_Reset(void) {
    TM_MFRC522_WriteRegister(CommandReg, 0x0F);
}

// --- Kh?i t?o h? th?ng ---
void TM_MFRC522_Init(void) {
    HAL_GPIO_WritePin(RC522_RST_PORT, RC522_RST_PIN, GPIO_PIN_SET);
    TM_MFRC522_Reset();
    TM_MFRC522_WriteRegister(TModeReg, 0x8D);
    TM_MFRC522_WriteRegister(TPrescalerReg, 0x3E);
    TM_MFRC522_WriteRegister(TReloadRegL, 30);
    TM_MFRC522_WriteRegister(TReloadRegH, 0);
    TM_MFRC522_WriteRegister(TxAutoReg, 0x40);
    TM_MFRC522_WriteRegister(ModeReg, 0x3D);
    TM_MFRC522_WriteRegister(RFCfgReg, 0x70); // Kích sóng 48dB
    TM_MFRC522_AntennaOn();
}

// --- Hàm Giao Ti?p C?t Lõi (G?i/Nh?n FIFO) ---
uint8_t TM_MFRC522_ToCard(uint8_t command, uint8_t* sendData, uint8_t sendLen, uint8_t* backData, uint16_t* backLen) {
    uint8_t status = MI_ERR;
    uint8_t irqEn = 0x00, waitIRq = 0x00;
    uint8_t lastBits, n;
    uint16_t i;

    if (command == 0x0E) { irqEn = 0x12; waitIRq = 0x10; }
    if (command == 0x0C) { irqEn = 0x77; waitIRq = 0x30; }

    TM_MFRC522_WriteRegister(ComIEnReg, irqEn | 0x80);
    TM_MFRC522_ClearBitMask(ComIrqReg, 0x80);
    TM_MFRC522_SetBitMask(FIFOLevelReg, 0x80);

    TM_MFRC522_WriteRegister(CommandReg, 0x00); // Idle

    for (i = 0; i < sendLen; i++) TM_MFRC522_WriteRegister(FIFODataReg, sendData[i]);

    TM_MFRC522_WriteRegister(CommandReg, command);
    if (command == 0x0C) TM_MFRC522_SetBitMask(BitFramingReg, 0x80);

    i = 2000;
    do {
        n = TM_MFRC522_ReadRegister(ComIrqReg);
        i--;
    } while ((i != 0) && !(n & 0x01) && !(n & waitIRq));

    TM_MFRC522_ClearBitMask(BitFramingReg, 0x80);

    if (i != 0) {
        if (!(TM_MFRC522_ReadRegister(ErrorReg) & 0x1B)) {
            status = MI_OK;
            if (n & irqEn & 0x01) status = MI_NOTAGERR;
            if (command == 0x0C) {
                n = TM_MFRC522_ReadRegister(FIFOLevelReg);
                lastBits = TM_MFRC522_ReadRegister(ControlReg) & 0x07;
                if (lastBits) *backLen = (n - 1) * 8 + lastBits; else *backLen = n * 8;
                if (n == 0) n = 1; if (n > 16) n = 16;
                for (i = 0; i < n; i++) backData[i] = TM_MFRC522_ReadRegister(FIFODataReg);
            }
        } else status = MI_ERR;
    }
    return status;
}

// --- Tìm th? (Bu?c 1) ---
uint8_t TM_MFRC522_Request(uint8_t reqMode, uint8_t* TagType) {
    uint8_t status;
    uint16_t backBits;
    TM_MFRC522_WriteRegister(BitFramingReg, 0x07);
    TagType[0] = reqMode;
    status = TM_MFRC522_ToCard(0x0C, TagType, 1, TagType, &backBits);
    if ((status != MI_OK) || (backBits != 0x10)) status = MI_ERR;
    return status;
}

// --- Ch?ng va ch?m & Ð?c UID 5 Byte (Bu?c 2) ---
uint8_t TM_MFRC522_Anticoll(uint8_t* serNum) {
    uint8_t status, i, serNumCheck = 0;
    uint16_t unLen;
    TM_MFRC522_WriteRegister(BitFramingReg, 0x00);
    serNum[0] = 0x93;
    serNum[1] = 0x20;
    status = TM_MFRC522_ToCard(0x0C, serNum, 2, serNum, &unLen);
    if (status == MI_OK) {
        for (i = 0; i < 4; i++) serNumCheck ^= serNum[i]; // T? d?ng tính BCC
        if (serNumCheck != serNum[4]) status = MI_ERR;    // T? d?ng ch?n BCC sai
    }
    return status;
}

// --- Hàm G?p Nhanh: V?a tìm v?a d?c UID ---
uint8_t TM_MFRC522_Check(uint8_t* id) {
    uint8_t status;
    status = TM_MFRC522_Request(PICC_REQIDL, id);
    if (status == MI_OK) {
        status = TM_MFRC522_Anticoll(id);
    }
    return status;
}

// Tính CRC cho các l?nh ph?c t?p
void TM_MFRC522_CalculateCRC(uint8_t* pIndata, uint8_t len, uint8_t* pOutData) {
    uint8_t i, n;
    TM_MFRC522_ClearBitMask(DivIrqReg, 0x04);
    TM_MFRC522_SetBitMask(FIFOLevelReg, 0x80);
    for (i = 0; i < len; i++) TM_MFRC522_WriteRegister(FIFODataReg, pIndata[i]);
    TM_MFRC522_WriteRegister(CommandReg, 0x03);
    i = 0xFF;
    do {
        n = TM_MFRC522_ReadRegister(DivIrqReg);
        i--;
    } while ((i != 0) && !(n & 0x04));
    pOutData[0] = TM_MFRC522_ReadRegister(CRCResultRegL);
    pOutData[1] = TM_MFRC522_ReadRegister(CRCResultRegM);
}

// --- Ch?n Th? (Bu?c 3) ---
uint8_t TM_MFRC522_SelectTag(uint8_t* serNum) {
    uint8_t i, status;
    uint16_t recvBits;
    uint8_t buffer[9];
    buffer[0] = 0x93;
    buffer[1] = 0x70;
    for (i = 0; i < 5; i++) buffer[i + 2] = *(serNum + i);
    TM_MFRC522_CalculateCRC(buffer, 7, &buffer[7]);
    status = TM_MFRC522_ToCard(0x0C, buffer, 9, buffer, &recvBits);
    if ((status == MI_OK) && (recvBits == 0x18)) return buffer[0]; else return 0;
}

// --- Xác th?c M?t Kh?u (Bu?c 4) ---
uint8_t TM_MFRC522_Auth(uint8_t authMode, uint8_t BlockAddr, uint8_t* Sectorkey, uint8_t* serNum) {
    uint8_t status;
    uint16_t recvBits;
    uint8_t buff[12];
    buff[0] = authMode;
    buff[1] = BlockAddr;
    for (uint8_t i = 0; i < 6; i++) buff[i + 2] = *(Sectorkey + i);
    for (uint8_t i = 0; i < 4; i++) buff[i + 8] = *(serNum + i);
    status = TM_MFRC522_ToCard(0x0E, buff, 12, buff, &recvBits);
    if ((status != MI_OK) || (!(TM_MFRC522_ReadRegister(Status2Reg) & 0x08))) status = MI_ERR;
    return status;
}

// --- Ð?c D? Li?u 16 Byte (Bu?c 5A) ---
uint8_t TM_MFRC522_Read(uint8_t blockAddr, uint8_t* recvData) {
    uint8_t status;
    uint16_t unLen;
    recvData[0] = 0x30;
    recvData[1] = blockAddr;
    TM_MFRC522_CalculateCRC(recvData, 2, &recvData[2]);
    status = TM_MFRC522_ToCard(0x0C, recvData, 4, recvData, &unLen);
    if ((status != MI_OK) || (unLen != 0x90)) status = MI_ERR;
    return status;
}

// --- Ghi D? Li?u 16 Byte (Bu?c 5B) ---
uint8_t TM_MFRC522_Write(uint8_t blockAddr, uint8_t* writeData) {
    uint8_t status;
    uint16_t recvBits;
    uint8_t buff[18];
    buff[0] = 0xA0;
    buff[1] = blockAddr;
    TM_MFRC522_CalculateCRC(buff, 2, &buff[2]);
    status = TM_MFRC522_ToCard(0x0C, buff, 4, buff, &recvBits);
    if ((status != MI_OK) || (recvBits != 4) || ((buff[0] & 0x0F) != 0x0A)) status = MI_ERR;
    if (status == MI_OK) {
        for (uint8_t i = 0; i < 16; i++) buff[i] = *(writeData + i);
        TM_MFRC522_CalculateCRC(buff, 16, &buff[16]);
        status = TM_MFRC522_ToCard(0x0C, buff, 18, buff, &recvBits);
        if ((status != MI_OK) || (recvBits != 4) || ((buff[0] & 0x0F) != 0x0A)) status = MI_ERR;
    }
    return status;
}

// --- Ðua th? vào tr?ng thái ng? ---
void TM_MFRC522_Halt(void) {
    uint16_t unLen;
    uint8_t buff[4];
    buff[0] = 0x50;
    buff[1] = 0x00;
    TM_MFRC522_CalculateCRC(buff, 2, &buff[2]);
    TM_MFRC522_ToCard(0x0C, buff, 4, buff, &unLen);
}