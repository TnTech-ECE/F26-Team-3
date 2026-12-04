/* sd_test.c - SPI microSD smoke test for STM32 + FatFs (CubeMX / HAL)
 *
 * Usage in main.c:
 *   #include "sd_test.h"   (or just declare the two functions below)
 *   ... after MX_FATFS_Init() and MX_SPIx_Init() ...
 *   while (1) { SD_Test_Poll(); HAL_Delay(500); }
 *
 * Adjust the CONFIG block to match your CubeMX project.
 */
#include "main.h"
#include "fatfs.h"
#include "diskio.h"
#include "sd_spi.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* ---------------- CONFIG ---------------- */
/* Debug UART handle: huart2 for USART2, hlpuart1 for LPUART1, etc.
 * Change ONLY this line to match the handle CubeMX generated in main.c. */
#define DEBUG_UART  huart2
extern UART_HandleTypeDef DEBUG_UART;

/* Own FatFs object and drive path, so this file doesn't depend on the
 * variable names CubeMX generates. "0:" is the drive your driver registers. */
static FATFS sd_fs;
#define FS_OBJ   sd_fs
#define FS_PATH  "0:"

/* Card detect: set USE_CD_PIN to 1 only if your breakout has a CD pin
 * wired to a GPIO input. Otherwise the code probes the card over SPI. */
#define USE_CD_PIN     0
#define SD_CD_PORT     GPIOA
#define SD_CD_PIN      GPIO_PIN_0
#define CD_ACTIVE_LOW  1
/* ---------------------------------------- */

/* Lets printf() go out the UART (CubeIDE / newlib) */
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&DEBUG_UART, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

static const char TEST_LINE[] = "Hello from STM32 SD test\r\n";

/* Returns true if a card is present. */
static bool SD_CardInserted(bool currently_mounted)
{
#if USE_CD_PIN
    GPIO_PinState s = HAL_GPIO_ReadPin(SD_CD_PORT, SD_CD_PIN);
    (void)currently_mounted;
    return CD_ACTIVE_LOW ? (s == GPIO_PIN_RESET) : (s == GPIO_PIN_SET);
#else
    /* No CD pin: ask the card something. */
    static BYTE sec[512] __attribute__((aligned(4)));
    if (currently_mounted) {
        return disk_read(0, sec, 0, 1) == RES_OK;       /* read sector 0 */
    }
    /* Call the driver init directly: ST's diskio.c only runs the driver's
     * init once, so disk_initialize() would report "ready" forever. */
    return SD_SPI_Init() == 0;
#endif
}

/* Mount, write a file, read it back, compare. Returns true on success. */
bool SD_Test_Run(void)
{
    FIL     f;
    FRESULT r;
    UINT    n;
    char    rd[64] = {0};

    r = f_mount(&FS_OBJ, FS_PATH, 1);                   /* 1 = mount now */
    if (r != FR_OK) {
        printf("mount failed: %d\r\n", r);
        if (r == FR_NO_FILESYSTEM) {
            /* Diagnostic: look at sector 0 to see if the driver reads sanely */
            static BYTE s0[512] __attribute__((aligned(4)));
            DRESULT dr = disk_read(0, s0, 0, 1);
            printf("sector 0: disk_read=%d, sig=%02X%02X, part1 type=0x%02X\r\n",
                   dr, s0[510], s0[511], s0[450]);
        }
        return false;
    }

    /* Capacity info (proves the FAT32 volume is readable) */
    DWORD free_clust;
    FATFS *fsp;
    if (f_getfree(FS_PATH, &free_clust, &fsp) == FR_OK) {
        uint32_t total_mb = (uint32_t)(((uint64_t)(fsp->n_fatent - 2) * fsp->csize) / 2048);
        uint32_t free_mb  = (uint32_t)(((uint64_t)free_clust * fsp->csize) / 2048);
        printf("card: %lu MB total, %lu MB free\r\n",
               (unsigned long)total_mb, (unsigned long)free_mb);
    }

    /* WRITE */
    r = f_open(&f, "test.txt", FA_CREATE_ALWAYS | FA_WRITE);
    if (r != FR_OK) { printf("open(write) failed: %d\r\n", r); return false; }
    r = f_write(&f, TEST_LINE, sizeof(TEST_LINE) - 1, &n);
    if (r != FR_OK || n != sizeof(TEST_LINE) - 1) {
        printf("write failed: %d (wrote %u)\r\n", r, n);
        f_close(&f);
        return false;
    }
    f_sync(&f);
    f_close(&f);

    /* READ BACK */
    r = f_open(&f, "test.txt", FA_READ);
    if (r != FR_OK) { printf("open(read) failed: %d\r\n", r); return false; }
    r = f_read(&f, rd, sizeof(rd) - 1, &n);
    f_close(&f);
    if (r != FR_OK) { printf("read failed: %d\r\n", r); return false; }

    if (n == sizeof(TEST_LINE) - 1 && memcmp(rd, TEST_LINE, n) == 0) {
        printf("SD TEST PASSED: wrote and verified %u bytes\r\n", n);
        return true;
    }
    printf("SD TEST FAILED: data mismatch\r\n");
    return false;
}

/* Call every ~500 ms from the main loop. Handles insert/remove. */
void SD_Test_Poll(void)
{
    static bool mounted = false;
    static bool first = true;
    static uint8_t tick = 0;

    if (first) {
        setvbuf(stdout, NULL, _IONBF, 0);    /* send printf out immediately */
        printf("SD_Test_Poll running\r\n");
        first = false;
    }

    bool present = SD_CardInserted(mounted);

    if (++tick >= 4) {                       /* ~every 2 s at a 500 ms poll */
        tick = 0;
        printf("heartbeat: card present=%d, mounted=%d\r\n", present, mounted);
        if (!present) printf("  init cmd0=0x%02X cmd8=0x%02X\r\n", sd_dbg_cmd0, sd_dbg_cmd8);
    }

    if (present && !mounted) {
        printf("Card inserted\r\n");
        mounted = SD_Test_Run();     /* stays false (and retries) if test fails */
    }
    else if (!present && mounted) {
        printf("Card removed\r\n");
        f_mount(NULL, FS_PATH, 0);   /* unmount */
        mounted = false;
    }
}
