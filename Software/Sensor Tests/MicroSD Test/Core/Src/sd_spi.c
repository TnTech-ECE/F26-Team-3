/* sd_spi.c - minimal SPI-mode SD/SDHC driver for FatFs (STM32 HAL)
 * Put this file in Core/Src.
 *
 * Based on the classic ChaN SPI MMC/SD approach. Supports SDv1 and
 * SDv2/SDHC/SDXC cards in SPI mode, single-block reads and writes.
 *
 * SPI settings in CubeMX: Full-Duplex Master, 8-bit, MSB first,
 * CPOL = Low, CPHA = 1 Edge (mode 0). Use a prescaler giving <= 400 kHz
 * (e.g. 256 at 80 MHz); card init requires a slow clock.
 */
#include "main.h"
#include "sd_spi.h"
#include <string.h>

/* ---------------- CONFIG ---------------- */
extern SPI_HandleTypeDef hspi2;                 /* your SPI handle */
#define SD_SPI      (&hspi2)

/* CS pin: label the GPIO "SD_CS" in CubeMX and these come from main.h */
#define CS_LOW()    HAL_GPIO_WritePin(SD_CS_GPIO_Port, SD_CS_Pin, GPIO_PIN_RESET)
#define CS_HIGH()   HAL_GPIO_WritePin(SD_CS_GPIO_Port, SD_CS_Pin, GPIO_PIN_SET)
/* ---------------------------------------- */

/* SD commands */
#define CMD0     (0)
#define CMD8     (8)
#define CMD9     (9)
#define CMD16    (16)
#define CMD17    (17)
#define CMD24    (24)
#define CMD55    (55)
#define CMD58    (58)
#define ACMD41   (0x80 + 41)   /* bit 7 set = "send CMD55 first" */

/* Card type flags */
#define CT_SD1   0x02
#define CT_SD2   0x04
#define CT_BLOCK 0x08          /* block addressing (SDHC/SDXC) */

volatile uint8_t sd_dbg_cmd0 = 0xEE, sd_dbg_cmd8 = 0xEE;

static volatile DSTATUS Stat = STA_NOINIT;
static uint8_t card_type = 0;
static uint8_t ff_buf[512];    /* filled with 0xFF, used as dummy TX data */

/* ---------- low-level SPI helpers ---------- */
static uint8_t xchg(uint8_t d)
{
    uint8_t r = 0xFF;
    HAL_SPI_TransmitReceive(SD_SPI, &d, &r, 1, 100);
    return r;
}

static int wait_ready(uint32_t ms)
{
    uint32_t t = HAL_GetTick();
    uint8_t d;
    do {
        d = xchg(0xFF);
    } while (d != 0xFF && (HAL_GetTick() - t) < ms);
    return d == 0xFF;
}

static void deselect(void)
{
    CS_HIGH();
    xchg(0xFF);                /* give the card 8 clocks to release MISO */
}

static int select_card(void)
{
    CS_LOW();
    xchg(0xFF);
    if (wait_ready(500)) return 1;
    deselect();
    return 0;
}

/* Receive one 512-byte data block (after the 0xFE token) */
static int rcvr_datablock(uint8_t *buf, UINT btr)
{
    uint8_t token;
    uint32_t t = HAL_GetTick();

    do {
        token = xchg(0xFF);
    } while (token == 0xFF && (HAL_GetTick() - t) < 200);
    if (token != 0xFE) return 0;

    if (HAL_SPI_TransmitReceive(SD_SPI, ff_buf, buf, btr, 1000) != HAL_OK) return 0;
    xchg(0xFF); xchg(0xFF);    /* discard CRC */
    return 1;
}

/* Send one 512-byte data block with the given token */
static int xmit_datablock(const uint8_t *buf, uint8_t token)
{
    uint8_t resp;

    if (!wait_ready(500)) return 0;
    xchg(token);
    if (HAL_SPI_Transmit(SD_SPI, (uint8_t *)buf, 512, 1000) != HAL_OK) return 0;
    xchg(0xFF); xchg(0xFF);    /* dummy CRC */
    resp = xchg(0xFF);
    return (resp & 0x1F) == 0x05;   /* data accepted */
}

/* Send a command, return R1 response (0xFF = no response / not ready) */
static uint8_t send_cmd(uint8_t cmd, uint32_t arg)
{
    uint8_t n, res;

    if (cmd & 0x80) {          /* ACMDx = CMD55 + CMDx */
        cmd &= 0x7F;
        res = send_cmd(CMD55, 0);
        if (res > 1) return res;
    }

    deselect();
    if (!select_card()) return 0xFF;

    xchg(0x40 | cmd);
    xchg((uint8_t)(arg >> 24));
    xchg((uint8_t)(arg >> 16));
    xchg((uint8_t)(arg >> 8));
    xchg((uint8_t)arg);
    n = 0x01;                  /* dummy CRC + stop bit */
    if (cmd == CMD0) n = 0x95;
    if (cmd == CMD8) n = 0x87;
    xchg(n);

    n = 10;
    do {
        res = xchg(0xFF);
    } while ((res & 0x80) && --n);
    return res;
}

/* ---------- FatFs-facing functions ---------- */
DSTATUS SD_SPI_Init(void)
{
    uint8_t n, ty = 0, ocr[4];
    uint32_t t;

    memset(ff_buf, 0xFF, sizeof ff_buf);
    card_type = 0;

    CS_HIGH();
    for (n = 10; n; n--) xchg(0xFF);        /* 80 clocks with CS high */

    uint8_t r = 0xFF;                       /* try CMD0 a few times */
    sd_dbg_cmd8 = 0xEE;
    for (n = 0; n < 5 && r != 1; n++) {
        r = send_cmd(CMD0, 0);
        if (r != 1) HAL_Delay(5);
    }
    sd_dbg_cmd0 = r;

    if (r == 1) {                           /* card is in idle state */
        t = HAL_GetTick();
        sd_dbg_cmd8 = send_cmd(CMD8, 0x1AA);
        if (sd_dbg_cmd8 == 1) {             /* SDv2 */
            for (n = 0; n < 4; n++) ocr[n] = xchg(0xFF);
            if (ocr[2] == 0x01 && ocr[3] == 0xAA) {
                while ((HAL_GetTick() - t) < 1000 && send_cmd(ACMD41, 1UL << 30)) { }
                if ((HAL_GetTick() - t) < 1000 && send_cmd(CMD58, 0) == 0) {
                    for (n = 0; n < 4; n++) ocr[n] = xchg(0xFF);
                    ty = (ocr[0] & 0x40) ? (CT_SD2 | CT_BLOCK) : CT_SD2;
                }
            }
        } else {                            /* SDv1 */
            if (send_cmd(ACMD41, 0) <= 1) {
                while ((HAL_GetTick() - t) < 1000 && send_cmd(ACMD41, 0)) { }
                if ((HAL_GetTick() - t) < 1000 && send_cmd(CMD16, 512) == 0) ty = CT_SD1;
            }
        }
    }

    card_type = ty;
    deselect();
    Stat = ty ? 0 : STA_NOINIT;
    return Stat;
}

DSTATUS SD_SPI_Status(void)
{
    return Stat;
}

DRESULT SD_SPI_Read(BYTE *buf, DWORD sector, UINT count)
{
    if (!count) return RES_PARERR;
    if (Stat & STA_NOINIT) return RES_NOTRDY;

    while (count) {
        DWORD addr = (card_type & CT_BLOCK) ? sector : sector * 512;
        if (send_cmd(CMD17, addr) != 0) break;
        if (!rcvr_datablock(buf, 512)) break;
        buf += 512; sector++; count--;
    }
    deselect();
    return count ? RES_ERROR : RES_OK;
}

DRESULT SD_SPI_Write(const BYTE *buf, DWORD sector, UINT count)
{
    if (!count) return RES_PARERR;
    if (Stat & STA_NOINIT) return RES_NOTRDY;

    while (count) {
        DWORD addr = (card_type & CT_BLOCK) ? sector : sector * 512;
        if (send_cmd(CMD24, addr) != 0) break;
        if (!xmit_datablock(buf, 0xFE)) break;
        buf += 512; sector++; count--;
    }
    deselect();
    return count ? RES_ERROR : RES_OK;
}

DRESULT SD_SPI_Ioctl(BYTE cmd, void *buf)
{
    DRESULT res = RES_ERROR;
    uint8_t csd[16], n;
    DWORD csize;

    if (Stat & STA_NOINIT) return RES_NOTRDY;

    switch (cmd) {
    case CTRL_SYNC:                         /* wait for pending write to finish */
        if (select_card()) res = RES_OK;
        break;

    case GET_SECTOR_COUNT:
        if (send_cmd(CMD9, 0) == 0 && rcvr_datablock(csd, 16)) {
            if ((csd[0] >> 6) == 1) {       /* CSD v2 (SDHC/SDXC) */
                csize = csd[9] + ((WORD)csd[8] << 8) + ((DWORD)(csd[7] & 63) << 16) + 1;
                *(DWORD *)buf = csize << 10;
            } else {                        /* CSD v1 */
                n = (csd[5] & 15) + ((csd[10] & 128) >> 7) + ((csd[9] & 3) << 1) + 2;
                csize = (csd[8] >> 6) + ((WORD)csd[7] << 2) + ((WORD)(csd[6] & 3) << 10) + 1;
                *(DWORD *)buf = csize << (n - 9);
            }
            res = RES_OK;
        }
        break;

    case GET_SECTOR_SIZE:
        *(WORD *)buf = 512;
        res = RES_OK;
        break;

    case GET_BLOCK_SIZE:
        *(DWORD *)buf = 1;
        res = RES_OK;
        break;

    default:
        res = RES_PARERR;
    }

    deselect();
    return res;
}
