#include "st7735.h"

/**
 * @brief SPI send buffer function
 * @param buf data pointer
 * @param size data buf size
 * @retval 0 -> OK, 1 - error
 */
/* uint8_t ST7735_SPI_Transmit(uint8_t *buf, uint8_t size) {
    uint32_t stuck_cnt = 0;

    for (uint8_t i = 0; i < size; i++) {
        while (!LL_SPI_IsActiveFlag_TXE(SPI1)) {
            if (stuck_cnt++ >= 100000)
                return 1;
        }
        LL_SPI_TransmitData8(SPI1, buf[i]);
    }

    //Wait until BSY (busy) flag clears
    while (LL_SPI_IsActiveFlag_BSY(SPI1)) {
        if (stuck_cnt++ >= 100000)
            return 1;
    }

    return 0;
}
*/

/**
 * @brief send data byte
 * @param data data byte
 * @retval disp_t -> display status code
 */
static inline disp_t ST7735_SendData(uint8_t data) {
    ST7735_DC_DATA();
    if (ST7735_SPI_TX((uint8_t *)&data, 1)) {
        return DISP_ERR_HAL;
    }
    return DISP_OK;
}

/**
 * @brief send command byte
 * @param cmd command byte
 * @retval disp_t -> display status code
 */
static inline disp_t ST7735_SendCmd(uint8_t cmd) {
    ST7735_DC_CMD();
    if (ST7735_SPI_TX((uint8_t *)&cmd, 1)) {
        return DISP_ERR_HAL;
    }
    return DISP_OK;
}

/**
 * @brief Send data buffer
 * @param buff Data buffer pointer
 * @param buff_size Buffer size in bytes
 * @retval disp_t -> display status code
 */
static inline disp_t ST7735_SendBuf(uint8_t *buf, uint8_t buf_size) {
    if (!buf) {
        return DISP_ERR_EMP_PTR;
    }
    ST7735_DC_DATA();
    if (ST7735_SPI_TX(buf, buf_size)) {
        return DISP_ERR_HAL;
    }
    return DISP_OK;
}

/*------------Public functions----------*/

/**
 * @brief Reset display
 * @param none
 * @retval none
 */
static void ST7735_Reset(void) {
    ST7735_RST_ON();
    ST7735_DELAY_MS(5);
    ST7735_RST_OFF();
    ST7735_DELAY_MS(150);
}

/**
 * @brief Initialize ST7735 display
 * @param none
 * @retval disp_t -> display status code
 */
disp_t ST7735_Init(void) {
    disp_t err = DISP_OK;
    uint8_t reg_data[10] = {
        0,
    };

    // Hardware reset
    ST7735_Reset();

    // Software reset
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_SWRESET);
    ST7735_UNSELECT();
    ST7735_DELAY_MS(50); // 150

    // Sleep out
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_SLPOUT);
    ST7735_UNSELECT();
    ST7735_DELAY_MS(150); // 500

    // Frame rate control 1
    ST7735_SELECT();
    reg_data[0] = 0x01;
    reg_data[1] = 0x2C;
    reg_data[2] = 0x2D;
    err |= ST7735_SendCmd(ST7735_FRMCTR1);
    err |= ST7735_SendBuf(reg_data, 3);
    ST7735_UNSELECT();

    // Frame rate control 2
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_FRMCTR2);
    err |= ST7735_SendBuf(reg_data, 3);
    ST7735_UNSELECT();

    // Frame rate control 3
    ST7735_SELECT();
    reg_data[3] = 0x01;
    reg_data[4] = 0x2C;
    reg_data[5] = 0x2D;
    err |= ST7735_SendCmd(ST7735_FRMCTR3);
    err |= ST7735_SendBuf(reg_data, 6);
    ST7735_UNSELECT();

    // Frame rate control 4
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_INVCTR);
    err |= ST7735_SendData(0x07);
    ST7735_UNSELECT();

    // VCOM control 1
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_VMCTR1);
    err |= ST7735_SendData(0x0E);
    ST7735_UNSELECT();

    // Invert off
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_INVOFF);
    ST7735_UNSELECT();

    // Orientation
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_MADCTL);
    err |= ST7735_SendData(ST7735_ROTATION);
    ST7735_UNSELECT();

    // Color mode (16-bit)
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_COLMOD);
    err |= ST7735_SendData(0x05);
    ST7735_UNSELECT();

    // Gamma set
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_GAMSET);
    err |= ST7735_SendData(0x04);
    ST7735_UNSELECT();

    // Normal display on
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_NORON);
    ST7735_UNSELECT();
    ST7735_DELAY_MS(10);

    // Display on
    ST7735_SELECT();
    err |= ST7735_SendCmd(ST7735_DISPON);
    ST7735_UNSELECT();
    ST7735_DELAY_MS(100);

    return err;
}

/**
 * @brief Set address window
 * @param ax_x0 Start X
 * @param ax_y0 Start Y
 * @param ax_x1 End X
 * @param ax_y1 End Y
 * @retval disp_t -> display status code
 */
disp_t ST7735_SetAddressWindow(uint16_t ax_x0, uint16_t ax_y0, uint16_t ax_x1,
                             uint16_t ax_y1){
    disp_t err = DISP_OK;
    uint8_t buf[4];

    ax_x0 += ST7735_XSTART;
    ax_x1 += ST7735_XSTART;
    ax_y0 += ST7735_YSTART;
    ax_y1 += ST7735_YSTART;

    // MSB first
    buf[0] = (uint8_t)(ax_x0 >> 8);
    buf[1] = (uint8_t)(ax_x0 & 0xFF);
    buf[2] = (uint8_t)(ax_x1 >> 8);
    buf[3] = (uint8_t)(ax_x1 & 0xFF);
    err |= ST7735_SendCmd(ST7735_CASET);
    err |= ST7735_SendBuf(buf, 4);

    buf[0] = (uint8_t)(ax_y0 >> 8);
    buf[1] = (uint8_t)(ax_y0 & 0xFF);
    buf[2] = (uint8_t)(ax_y1 >> 8);
    buf[3] = (uint8_t)(ax_y1 & 0xFF);
    err |= ST7735_SendCmd(ST7735_RASET);
    err |= ST7735_SendBuf(buf, 4);

    err |= ST7735_SendCmd(ST7735_RAMWR);

    return err;
}

/**
 * @brief Fill screen with color
 * @param color RGB565 color
 * @retval disp_t -> display status code
 */
disp_t ST7735_FillScreen(uint16_t color) {
    disp_t err = DISP_OK;
    uint8_t data[2] = {(uint8_t)(color >> 8), (uint8_t)(color & 0xFF)};

    ST7735_SELECT();
    err |= ST7735_SetAddressWindow(0, 0, ST7735_WIDTH - 1, ST7735_HEIGHT - 1);
    ST7735_DC_DATA();
    for (uint32_t i = 0; i < ST7735_WIDTH * ST7735_HEIGHT; i++) {
        err |= ST7735_SendBuf(data, 2);
    }
    ST7735_UNSELECT();

    return err;
}

/*     // Positive gamma correction
    ST7735_SendCmd(ST7735_GMCTRP1);
    ST7735_SendData(0x02);
    ST7735_SendData(0x1C);
    ST7735_SendData(0x07);
    ST7735_SendData(0x12);
    ST7735_SendData(0x37);
    ST7735_SendData(0x32);
    ST7735_SendData(0x29);
    ST7735_SendData(0x2D);
    ST7735_SendData(0x29);
    ST7735_SendData(0x25);
    ST7735_SendData(0x2B);
    ST7735_SendData(0x39);
    ST7735_SendData(0x00);
    ST7735_SendData(0x01);
    ST7735_SendData(0x03);
    ST7735_SendData(0x10);

    // Negative gamma correction
    ST7735_SendCmd(ST7735_GMCTRN1);
    ST7735_SendData(0x03);
    ST7735_SendData(0x1D);
    ST7735_SendData(0x07);
    ST7735_SendData(0x06);
    ST7735_SendData(0x2E);
    ST7735_SendData(0x2C);
    ST7735_SendData(0x29);
    ST7735_SendData(0x2D);
    ST7735_SendData(0x2E);
    ST7735_SendData(0x2E);
    ST7735_SendData(0x37);
    ST7735_SendData(0x3F);
    ST7735_SendData(0x00);
    ST7735_SendData(0x00);
    ST7735_SendData(0x02);
    ST7735_SendData(0x10);
        // Power control 1
    ST7735_SendCmd(ST7735_PWCTR1);
    ST7735_SendData(0xA2);
    ST7735_SendData(0x02);
    ST7735_SendData(0x84);

    // Power control 2
    ST7735_SendCmd(ST7735_PWCTR2);
    ST7735_SendData(0xC5);

    // Power control 3
    ST7735_SendCmd(ST7735_PWCTR3);
    ST7735_SendData(0x0A);
    ST7735_SendData(0x00);

    // Power control 4
    ST7735_SendCmd(ST7735_PWCTR4);
    ST7735_SendData(0x8A);
    ST7735_SendData(0x2A);

    // Power control 5
    ST7735_SendCmd(ST7735_PWCTR5);
    ST7735_SendData(0x8A);
    ST7735_SendData(0xEE);
    */