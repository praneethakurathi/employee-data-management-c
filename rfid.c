#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/spi/spidev.h>
#include <sys/ioctl.h>
#include <string.h>
#include "rfid.h"
int spi_fd;

/*void gpio_export1(const char *gpio) {
	int fd = open("/sys/class/gpio/export", O_WRONLY);
	if (fd >= 0) 
	{
		perror("SUCCESSFULL to  OPEN the export file \n");
		if(write(fd, gpio, strlen(gpio)) == -1)
		{
                  perror("FAILED TO EXPORT GPIO_RFID - 25 \n");
		  return;
                }

		close(fd);
	}
}


void gpio_export1(const char *gpio) {
    char path[64];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s", gpio);

    // If the directory already exists, don't try to export it again
    if (access(path, F_OK) == 0) {
        return;
    }

    int fd = open("/sys/class/gpio/export", O_WRONLY);
    if (fd >= 0) {
        write(fd, gpio, strlen(gpio));
        close(fd);
    }
}*/

void gpio_export1(const char *gpio)
{
    char path[64];
    snprintf(path,sizeof(path),"/sys/class/gpio/gpio%s",gpio);

    if(access(path,F_OK)==0)
        return;

    int fd=open("/sys/class/gpio/export",O_WRONLY);
    if(fd>=0)
    {
        write(fd,gpio,strlen(gpio));
        close(fd);
    }
}
void gpio_direction1(const char *gpio, const char *dir) {
	char path[64];
	snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/direction", gpio);
	int fd = open(path, O_WRONLY);
	if (fd >= 0) {
		write(fd, dir, strlen(dir));
		close(fd);
	}
}

void gpio_write1(const char *gpio, const char *val) {
	char path[64];
	snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/value", gpio);
	int fd = open(path, O_WRONLY);
	if (fd >= 0) {
		write(fd, val, strlen(val));
		close(fd);
	}
} 


void mfrc522_reset() {
    gpio_write1(RST_GPIO, "0");
    usleep(10000);
    gpio_write1(RST_GPIO, "1");
    usleep(10000);
} 


uint8_t spi_transfer(uint8_t data) {
    uint8_t rx = 0;
    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)&data,
        .rx_buf = (unsigned long)&rx,
        .len = 1,
        .speed_hz = SPI_SPEED,
        .bits_per_word = 8,
    };

    int ret = ioctl(spi_fd, SPI_IOC_MESSAGE(1), &tr);


    if (ret < 1) {
        perror("SPI Transfer failed");
        return 0;
    }

    return rx;
}



void mfrc522_write(uint8_t reg, uint8_t val) {
    uint8_t tx[2] = { (reg << 1) & 0x7E, val };
    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)tx,
        .rx_buf = 0,
        .len = 2,
        .speed_hz = SPI_SPEED,
        .bits_per_word = 8,
    };

    if (ioctl(spi_fd, SPI_IOC_MESSAGE(1), &tr) < 1) {
        perror("SPI write failed");
    }
}


uint8_t mfrc522_read(uint8_t reg) {
    spi_transfer(((reg << 1) & 0x7E) | 0x80);
    return spi_transfer(0x00);
}


void antenna_on() {
    uint8_t val = mfrc522_read(TxControlReg);
    if ((val & 0x03) != 0x03) {
        mfrc522_write(TxControlReg, val | 0x03);
    }
}


void mfrc522_init() {
	mfrc522_write(CommandReg, 0x0F);  // Soft reset
	usleep(50000);
	mfrc522_write(TModeReg, 0x8D);
	mfrc522_write(TPrescalerReg, 0x3E);
	mfrc522_write(TReloadRegL, 30);
	mfrc522_write(TReloadRegH, 0);
	mfrc522_write(TxASKReg, 0x40);
	mfrc522_write(ModeReg, 0x3D);
	antenna_on();
}

int mfrc522_request(uint8_t reqMode, uint8_t *tagType) {
    mfrc522_write(BitFramingReg, 0x07); // send 7 bits, standard for REQA

    mfrc522_write(CommIEnReg, 0x30);       // Enable TX and RX IRQ
    mfrc522_write(CommIrqReg, 0x7F);       // Clear all IRQ flags
    mfrc522_write(FIFOLevelReg, 0x80);     // Flush FIFO

    mfrc522_write(FIFODataReg, reqMode);  // PICC_REQIDL = 0x26
    mfrc522_write(CommandReg, PCD_TRANSCEIVE);
    mfrc522_write(BitFramingReg, 0x87);  // StartSend=1

    // Wait for the command to complete
    int i;
    for (i = 0; i < 500; i++) {
        uint8_t irq = mfrc522_read(CommIrqReg);
        if (irq & 0x30) break; // RX or TX interrupt
        usleep(2000);
    }
    if (i == 200) {
        printf("Timeout waiting for IRQ\n");
        return 0;
    }

    uint8_t error = mfrc522_read(0x06); // ErrorReg
    if (error & 0x1B) {
        printf("Error during REQA: 0x%02X\n", error);
        return 0;
    }

    uint8_t level = mfrc522_read(FIFOLevelReg);

    if (level < 2) {
        //printf("Unexpected tagType length = %d\n", level);
        return 0;
    }

    tagType[0] = mfrc522_read(FIFODataReg);
    tagType[1] = mfrc522_read(FIFODataReg);


    return 1;
}


int mfrc522_anticoll(uint8_t *uid) {

    mfrc522_write(BitFramingReg, 0x00);
    mfrc522_write(CommandReg, PCD_TRANSCEIVE);
    mfrc522_write(FIFOLevelReg, 0x80);
    mfrc522_write(FIFODataReg, PICC_ANTICOLL);
    mfrc522_write(FIFODataReg, 0x20);
    mfrc522_write(CommandReg, PCD_TRANSCEIVE);
    mfrc522_write(BitFramingReg, 0x80);
    usleep(2000);

    uint8_t irq = mfrc522_read(CommIrqReg);
    if (irq & 0x01){ 
    printf("irq=%d\n",irq);
	    return 0;  // Timeout
		        }
    uint8_t level = mfrc522_read(FIFOLevelReg);
    if (level < 5) return 0;

    for (int i = 0; i < 5; i++)
     {
        uid[i] = mfrc522_read(FIFODataReg);
    }
    return 1;
}

uint64_t uid_to_num(uint8_t *uid) 
{
    uint64_t num = 0;
    for (int i = 0; i < 5; i++) 
    {
        num = (num << 8) | uid[i];
    }
    return num;
}


int  rfid_main() {
	/*gpio_export1(RST_GPIO);
	gpio_direction1(RST_GPIO, "out");*/
	gpio_write1(RST_GPIO, "1");
	mfrc522_reset();

	spi_fd = open(SPI_DEVICE, O_RDWR);
	if (spi_fd < 0) {
		perror("SPI open failed");
		return 1;
	}

	uint8_t mode = 0;
          
        if (ioctl(spi_fd, SPI_IOC_WR_MODE, &mode) == -1) 
	 {
          perror("Can't set SPI mode");
         }
	ioctl(spi_fd, SPI_IOC_WR_BITS_PER_WORD, &(uint8_t){8});

	ioctl(spi_fd, SPI_IOC_WR_MAX_SPEED_HZ, &(uint32_t){SPI_SPEED});

	uint8_t r_mode;
        
	ioctl(spi_fd, SPI_IOC_RD_MODE, &r_mode);
        

	mfrc522_init();

	uint8_t tx_control = mfrc522_read(TxControlReg);


	antenna_on();

	uint8_t tagType[2], uid[5];

	uint8_t version = mfrc522_read(0x37);
	//printf("MFRC522 VersionReg = 0x%02X\n", version);
	if (version == 0x00 || version == 0xFF) {
		printf("ERROR: MFRC522 not responding! Check wiring and power.\n");
		return 1;
	}


	while (1) 
	  {

		if (mfrc522_request(PICC_REQIDL, tagType)) 
		    {

			if (mfrc522_anticoll(uid))
		         {
			  //printf("Card UID: ");
			  /* for (int i = 0; i < 5; i++)
			        {
				 printf("%02X ", uid[i]);
				}*/
				printf("\n");
				uint64_t num = uid_to_num(uid);
                       	sleep(1);         //printf("UID as number: %d\n", num);
				return num;
			
			}
		   }
		usleep(500000);
	  }

	close(spi_fd);

}
