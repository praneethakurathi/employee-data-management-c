#ifndef RFID_H
#define RFID_H

#include <stdint.h>
//#include <gpiod.h>

/* SPI configuration */
#define SPI_DEVICE "/dev/spidev0.0"
#define SPI_SPEED  1000000

/* GPIO configuration */
#define RST_GPIO   "25"
#define GPIO_CHIP  "/dev/gpiochip0"
#define GPIO_LINE  20

/* MFRC522 Register Addresses */
#define CommandReg      0x01
#define CommIEnReg      0x02
#define CommIrqReg      0x04
#define FIFODataReg     0x09
#define FIFOLevelReg    0x0A
#define BitFramingReg   0x0D
#define ModeReg         0x11
#define TxControlReg    0x14
#define TxASKReg        0x15
#define TModeReg        0x2A
#define TPrescalerReg   0x2B
#define TReloadRegH     0x2C
#define TReloadRegL     0x2D

/* MFRC522 Commands */
#define PCD_TRANSCEIVE  0x0C
#define PICC_REQIDL     0x26
#define PICC_ANTICOLL   0x93

/* Optional file paths */
#define JSON_FILE       "employee_data.json"
#define SERIAL_PORT     "/dev/ttyUSB0"

/* GPIO helper functions */
void gpio_export1(const char *gpio);
void gpio_direction1(const char *gpio, const char *dir);
void gpio_write1(const char *gpio, const char *val);

/* MFRC522 functions */
void mfrc522_reset(void);
uint8_t spi_transfer(uint8_t data);
void mfrc522_write(uint8_t reg, uint8_t val);
uint8_t mfrc522_read(uint8_t reg);
void antenna_on(void);
void mfrc522_init(void);
int mfrc522_request(uint8_t reqMode, uint8_t *tagType);
int mfrc522_anticoll(uint8_t *uid);

/* Main RFID function: returns scanned UID as a number */
int rfid_main(void);

/* GPIO control function */
int gpio_main(int val);

#endif /* RFID_H */
