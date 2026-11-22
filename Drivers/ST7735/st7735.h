#ifndef __ST7735_H__
#define __ST7735_H__

#include "main.h"

/*------------DEFINES----------*/

// GPIO
#define ST7735_SELECT()                                                        \
    LL_GPIO_ResetOutputPin(ST7735_CS_GPIO_Port, ST7735_CS_Pin)
#define ST7735_UNSELECT()                                                      \
    LL_GPIO_SetOutputPin(ST7735_CS_GPIO_Port, ST7735_CS_Pin)
#define ST7735_DC_DATA()                                                       \
    LL_GPIO_SetOutputPin(ST7735_DC_GPIO_Port, ST7735_DC_Pin)
#define ST7735_DC_CMD()                                                        \
    LL_GPIO_ResetOutputPin(ST7735_DC_GPIO_Port, ST7735_DC_Pin)
#define ST7735_RST_ON()                                                        \
    LL_GPIO_ResetOutputPin(ST7735_RST_GPIO_Port, ST7735_RST_Pin)
#define ST7735_RST_OFF()                                                       \
    LL_GPIO_SetOutputPin(ST7735_RST_GPIO_Port, ST7735_RST_Pin)
#define ST7735_BL_ON() LL_GPIO_SetOutputPin(ST7735_BL_GPIO_Port, ST7735_BL_Pin)
#define ST7735_BL_OFF()                                                        \
    LL_GPIO_ResetOutputPin(ST7735_BL_GPIO_Port, ST7735_BL_Pin)

// SPI
#define ST7735_SPI_TX(buf, size) ST7735_SPI_Transmit(buf, size)

// delay
#define ST7735_DELAY_MS(ms) LL_mDelay(ms)

// display config
#define ST7735_WIDTH 160
#define ST7735_HEIGHT 128
#define ST7735_XSTART 0
#define ST7735_YSTART 0

// Rotation
// #define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MV) // 0
// #define ST7735_ROTATION ST7735_MADCTL_MY // 90
#define ST7735_ROTATION (ST7735_MADCTL_MY | ST7735_MADCTL_MV) // 180
// #define ST7735_ROTATION ST7735_MADCTL_MX // 270

// registers
#define ST7735_SWRESET 0x01
#define ST7735_SLPOUT 0x11
#define ST7735_NORON 0x13
#define ST7735_INVOFF 0x20
#define ST7735_INVON 0x21
#define ST7735_DISPON 0x29
#define ST7735_CASET 0x2A
#define ST7735_RASET 0x2B
#define ST7735_RAMWR 0x2C
#define ST7735_COLMOD 0x3A
#define ST7735_MADCTL 0x36
#define ST7735_FRMCTR1 0xB1
#define ST7735_FRMCTR2 0xB2
#define ST7735_FRMCTR3 0xB3
#define ST7735_INVCTR 0xB4
#define ST7735_PWCTR1 0xC0
#define ST7735_PWCTR2 0xC1
#define ST7735_PWCTR3 0xC2
#define ST7735_PWCTR4 0xC3
#define ST7735_PWCTR5 0xC4
#define ST7735_VMCTR1 0xC5
#define ST7735_GMCTRP1 0xE0
#define ST7735_GMCTRN1 0xE1
#define ST7735_GAMSET 0x26

#define ST7735_MADCTL_MY 0x80
#define ST7735_MADCTL_MX 0x40
#define ST7735_MADCTL_MV 0x20
#define ST7735_MADCTL_BGR 0x08

// colors
#define ST7735_BLACK 0x0000
#define ST7735_RED 0xF800
#define ST7735_GREEN 0x07E0
#define ST7735_BLUE 0x001F
#define ST7735_WHITE 0xFFFF

/*------------TYPES-------------*/
typedef enum disp_e {
    DISP_OK = 0,
    DISP_ERR_EMP_PTR = 0b1,
    DISP_ERR_HAL = 0b10
} disp_t;

/*------------FUNCTIONS----------*/
disp_t ST7735_Init(void);
disp_t ST7735_SetAddressWindow(uint16_t ax_x0, uint16_t ax_y0, uint16_t ax_x1,
                             uint16_t ax_y1);
disp_t ST7735_FillScreen(uint16_t color);

#endif
