/* sd_spi.h - minimal SPI-mode SD/SDHC driver for FatFs (STM32 HAL)
 * Put this file in Core/Inc. */
#ifndef SD_SPI_H
#define SD_SPI_H

#include "fatfs.h"
#include "diskio.h"

extern volatile uint8_t sd_dbg_cmd0, sd_dbg_cmd8;

DSTATUS SD_SPI_Init(void);      /* 0 = card ready, STA_NOINIT = no card / failed */
DSTATUS SD_SPI_Status(void);
DRESULT SD_SPI_Read(BYTE *buf, DWORD sector, UINT count);
DRESULT SD_SPI_Write(const BYTE *buf, DWORD sector, UINT count);
DRESULT SD_SPI_Ioctl(BYTE cmd, void *buf);

#endif /* SD_SPI_H */
