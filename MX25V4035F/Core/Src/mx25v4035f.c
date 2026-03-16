#include "mx25v4035f.h"

// ===================
// Private helpers
// ===================
static void Flash_SendCmd(SPI_HandleTypeDef *hspi, uint8_t *cmd, uint16_t len) {
    HAL_SPI_Transmit(hspi, cmd, len, HAL_MAX_DELAY);
}

// ===================
// Public Functions
// ===================
uint32_t Flash_ReadID(SPI_HandleTypeDef *hspi) {
    uint8_t cmd = FLASH_CMD_JEDEC_ID;
    uint8_t id[3];

    FLASH_CS_LOW();
    Flash_SendCmd(hspi, &cmd, 1);
    HAL_SPI_Receive(hspi, id, 3, HAL_MAX_DELAY);
    FLASH_CS_HIGH();

    return (id[0] << 16) | (id[1] << 8) | id[2];
}

void Flash_WriteEnable(SPI_HandleTypeDef *hspi) {
    uint8_t cmd = FLASH_CMD_WRITE_ENABLE;
    FLASH_CS_LOW();
    Flash_SendCmd(hspi, &cmd, 1);
    FLASH_CS_HIGH();
}

uint8_t Flash_ReadStatus(SPI_HandleTypeDef *hspi) {
    uint8_t cmd = FLASH_CMD_READ_STATUS;
    uint8_t status;
    FLASH_CS_LOW();
    Flash_SendCmd(hspi, &cmd, 1);
    HAL_SPI_Receive(hspi, &status, 1, HAL_MAX_DELAY);
    FLASH_CS_HIGH();
    return status;
}

void Flash_WaitBusy(SPI_HandleTypeDef *hspi) {
    while (Flash_ReadStatus(hspi) & 0x01);
}

void Flash_PageProgram(SPI_HandleTypeDef *hspi, uint32_t addr, uint8_t *data, uint16_t len) {
    uint8_t cmd[4];
    cmd[0] = FLASH_CMD_PAGE_PROGRAM;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    Flash_WriteEnable(hspi);

    FLASH_CS_LOW();
    Flash_SendCmd(hspi, cmd, 4);
    HAL_SPI_Transmit(hspi, data, len, HAL_MAX_DELAY);
    FLASH_CS_HIGH();

    Flash_WaitBusy(hspi);
}

void Flash_ReadData(SPI_HandleTypeDef *hspi, uint32_t addr, uint8_t *data, uint16_t len) {
    uint8_t cmd[4];
    cmd[0] = FLASH_CMD_READ_DATA;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    FLASH_CS_LOW();
    Flash_SendCmd(hspi, cmd, 4);
    HAL_SPI_Receive(hspi, data, len, HAL_MAX_DELAY);
    FLASH_CS_HIGH();
}

void Flash_SectorErase(SPI_HandleTypeDef *hspi, uint32_t addr) {
    uint8_t cmd[4];
    cmd[0] = FLASH_CMD_SECTOR_ERASE;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    Flash_WriteEnable(hspi);

    FLASH_CS_LOW();
    Flash_SendCmd(hspi, cmd, 4);
    FLASH_CS_HIGH();

    Flash_WaitBusy(hspi);
}

void Flash_ChipErase(SPI_HandleTypeDef *hspi) {
    uint8_t cmd = FLASH_CMD_CHIP_ERASE;

    Flash_WriteEnable(hspi);

    FLASH_CS_LOW();
    Flash_SendCmd(hspi, &cmd, 1);
    FLASH_CS_HIGH();

    Flash_WaitBusy(hspi);
}


