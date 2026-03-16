#ifndef __MX25V4035F_H
#define __MX25V4035F_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

// ===================
// Flash Command Set
// ===================
#define FLASH_CMD_WRITE_ENABLE   0x06
#define FLASH_CMD_READ_STATUS    0x05
#define FLASH_CMD_PAGE_PROGRAM   0x02
#define FLASH_CMD_READ_DATA      0x03
#define FLASH_CMD_SECTOR_ERASE   0x20    // 4KB
#define FLASH_CMD_CHIP_ERASE     0xC7
#define FLASH_CMD_JEDEC_ID       0x9F

// ===================
// Flash Parameters
// ===================
#define FLASH_PAGE_SIZE          256     // 256 bytes per page
#define FLASH_SECTOR_SIZE        4096    // 4KB sector
#define FLASH_TOTAL_SIZE         (512 * 1024) // 512KB = 4Mbit

// ===================
// CS Pin Config
// ===================
#define FLASH_CS_PORT   GPIOA
#define FLASH_CS_PIN    GPIO_PIN_4

#define FLASH_CS_LOW()   HAL_GPIO_WritePin(FLASH_CS_PORT, FLASH_CS_PIN, GPIO_PIN_RESET)
#define FLASH_CS_HIGH()  HAL_GPIO_WritePin(FLASH_CS_PORT, FLASH_CS_PIN, GPIO_PIN_SET)

// ===================
// Public API
// ===================
uint32_t Flash_ReadID(SPI_HandleTypeDef *hspi);
void Flash_WriteEnable(SPI_HandleTypeDef *hspi);
uint8_t Flash_ReadStatus(SPI_HandleTypeDef *hspi);
void Flash_WaitBusy(SPI_HandleTypeDef *hspi);

void Flash_PageProgram(SPI_HandleTypeDef *hspi, uint32_t addr, uint8_t *data, uint16_t len);
void Flash_ReadData(SPI_HandleTypeDef *hspi, uint32_t addr, uint8_t *data, uint16_t len);
void Flash_SectorErase(SPI_HandleTypeDef *hspi, uint32_t addr);
void Flash_ChipErase(SPI_HandleTypeDef *hspi);

#endif

