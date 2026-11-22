#ifndef __ST7789_H__
#define __ST7789_H__

#include "main.h"

/*------------DEFINES----------*/

// HAL GPIO
#define ST7789_SELECT() HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, 0)
#define ST7789_UNSELECT() HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, 1)
#define ST7789_DC_DATA() HAL_GPIO_WritePin(DISP_DC_GPIO_Port, DISP_DC_Pin, 1)
#define ST7789_DC_CMD() HAL_GPIO_WritePin(DISP_DC_GPIO_Port, DISP_DC_Pin, 0)
#define ST7789_RST_ON() HAL_GPIO_WritePin(DISP_RST_GPIO_Port, DISP_RST_Pin, 0)
#define ST7789_RST_OFF() HAL_GPIO_WritePin(DISP_RST_GPIO_Port, DISP_RST_Pin, 1)
#define ST7789_BL_ON()
#define ST7789_BL_OFF()

// HAL SPI
#define ST7789_SPI_TX(buf, size) HAL_SPI_Transmit(&hspi1, buf, size, 0xFF)

// DELAY
#define ST7789_DELAY_MS(ms) HAL_Delay(ms)

// DISPLAY CONFIG
#define ST7789_WIDTH 200U
#define ST7789_HEIGHT 200U
#define ST7789_XSTART 0U
#define ST7789_YSTART 0U

// ROTATION
// #define ST7789_ROTATION 0 //  default
// #define ST7789_ROTATION (ST7789_REG_MADCTL_MV | ST7789_REG_MADCTL_MX) // 90
// #define ST7789_ROTATION (ST7789_REG_MADCTL_MX | ST7789_REG_MADCTL_MY) // 180
#define ST7789_ROTATION (ST7789_REG_MADCTL_MV | ST7789_REG_MADCTL_MY) // 270

// COLORS ORDER
#define ST7789_CLR_ORDER ST7789_REG_MADCTL_RGB
// #define ST7789_CLR_ORDER ST7789_REG_MADCTL_BGR

// INVERSION
// #define ST7789_INVERSION ST7789_REG_INVON
#define ST7789_INVERSION ST7789_REG_INVOFF

// ST7789 REGISTERS
#define ST7789_REG_SWRESET 0x01 // reset controller
#define ST7789_REG_SLPIN 0x10   // sleep mode
#define ST7789_REG_SLPOUT 0x11  // exit sleep mode
#define ST7789_REG_PTLON 0x12   // Partial mode
#define ST7789_REG_NORON 0x13   // Normal display mode
#define ST7789_REG_INVOFF 0x20  // Display inversion off
#define ST7789_REG_INVON 0x21   // Display inversion on
#define ST7789_REG_GAMSET 0x26  // Gamma set
#define ST7789_REG_DISPOFF 0x28 // Display off/stop
#define ST7789_REG_DISPON 0x29  // Display on/start
#define ST7789_REG_CASET 0x2A   // Column address set
#define ST7789_REG_RASET 0x2B   // Row address set
#define ST7789_REG_RAMWR 0x2C   // Memory write
#define ST7789_REG_PTLAR 0x30   // Partial area

#define ST7789_REG_MADCTL 0x36     // Memory data access control
#define ST7789_REG_MADCTL_MY 0x80  // Row address order
#define ST7789_REG_MADCTL_MX 0x40  // Column address order
#define ST7789_REG_MADCTL_MV 0x20  // Row/column exchange 90
#define ST7789_REG_MADCTL_ML 0x10  // Vertical refresh order
#define ST7789_REG_MADCTL_MH 0x04  // Horizontal refresh order
#define ST7789_REG_MADCTL_RGB 0x00 // RGB order
#define ST7789_REG_MADCTL_BGR 0x08 // BGR order

#define ST7789_REG_RDID1 0xDA // Read ID1
#define ST7789_REG_RDID2 0xDB
#define ST7789_REG_RDID3 0xDC
#define ST7789_REG_RDID4 0xDD

#define ST7789_REG_COLMOD 0x3A       // Color mode
#define ST7789_REG_COLMOD_65K 0x50   // 65K colors: 16 bit/pixel, high nibble
#define ST7789_REG_COLMOD_262K 0x60  // 262K colors: 18 bit/pixel, high nibble
#define ST7789_REG_COLMOD_12bit 0x03 // 12 bit/pixel: RGB444, low nibble
#define ST7789_REG_COLMOD_16bit 0x05 // 16 bit/pixel: RGB565, low nibble
#define ST7789_REG_COLMOD_18bit 0x06 // 18 bit/pixel: RGB666, low nibble
#define ST7789_REG_COLMOD_16M 0x07   // 16M colors: 24 bit/pixel RGB888

// Convert to bytes
#define ST7789_HI_BYTE(x) ((uint8_t)(((uint16_t)(x)) >> 8))
#define ST7789_LO_BYTE(x) ((uint8_t)(((uint16_t)(x)) & 0xFF))

// colors
#define ST7789_BLACK 0x0000
#define ST7789_RED 0xF800
#define ST7789_GREEN 0x07E0
#define ST7789_BLUE 0x001F
#define ST7789_WHITE 0xFFFF

/*------------TYPES-------------*/
extern SPI_HandleTypeDef hspi1;
typedef enum disp_e {
    DISP_OK = 0,
    DISP_ERR_EMP_PTR = 0b1,
    DISP_ERR_HAL = 0b10
} disp_t;

/*------------FUNCIONS----------*/
disp_t ST7789_SendData(uint8_t data);
disp_t ST7789_SendCmd(uint8_t cmd);
disp_t ST7789_SendBuf(uint8_t *buf, uint8_t buf_size);

disp_t ST7789_Init(void);
disp_t ST7789_SetWindow(uint16_t ax_x0, uint16_t ax_y0, uint16_t ax_x1,
                        uint16_t ax_y1);
disp_t ST7789_FillScreen(uint16_t color);

#endif
