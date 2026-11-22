#include "st7789.h"

/**
 * @brief SPI send buffer function
 * @param buf data pointer
 * @param size data buf size
 * @retval 0 -> OK, 1 - error
 */
/* uint8_t ST7789_SPI_Transmit(uint8_t *buf, uint8_t size) {
    if(!buf) {
        return 1;
    }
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
} */

/**
 * @brief send data byte
 * @param data data byte
 * @retval disp_t -> display status code
 */
inline disp_t ST7789_SendData(uint8_t data) {
    ST7789_DC_DATA();
    if (ST7789_SPI_TX((uint8_t*)&data, 1)) {
        return DISP_ERR_HAL;
    }
    return DISP_OK;
}

/**
 * @brief send command byte
 * @param cmd command byte
 * @retval disp_t -> display status code
 */
inline disp_t ST7789_SendCmd(uint8_t cmd) {
    ST7789_DC_CMD();
    if (ST7789_SPI_TX((uint8_t*)&cmd, 1)) {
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
inline disp_t ST7789_SendBuf(uint8_t *buf, uint8_t buf_size) {
    if (!buf) {
        return DISP_ERR_EMP_PTR;
    }
    ST7789_DC_DATA();
    if (ST7789_SPI_TX((uint8_t*)buf, buf_size)) {
        return DISP_ERR_HAL;
    }
    return DISP_OK;
}

/**
 * @brief Reset display
 * @param none
 * @retval none
 */
static void ST7789_Reset(void) {
    ST7789_RST_ON();
    ST7789_DELAY_MS(10);
    ST7789_RST_OFF();
    ST7789_DELAY_MS(150);
}

/**
 * @brief Initialize ST7789 display
 * @param none
 * @retval disp_t -> display status code
 */
disp_t ST7789_Init(void) {
    disp_t err = DISP_OK;

    // hardware reset
    ST7789_Reset();

    // software reset
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_REG_SWRESET);
    ST7789_UNSELECT();
    ST7789_DELAY_MS(150);

    // sleep out
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_REG_SLPOUT);
    ST7789_UNSELECT();
    ST7789_DELAY_MS(500);

    // color mode
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_REG_COLMOD);
    err |= ST7789_SendData((ST7789_REG_COLMOD_65K | ST7789_REG_COLMOD_16bit |
                            ST7789_REG_MADCTL_ML));
    ST7789_UNSELECT();
    ST7789_DELAY_MS(10);

    // rotation & color order
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_REG_MADCTL);
    err |= ST7789_SendData(ST7789_ROTATION | ST7789_CLR_ORDER);
    ST7789_UNSELECT();
    ST7789_DELAY_MS(10);

    // inversion
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_INVERSION);
    ST7789_UNSELECT();
    ST7789_DELAY_MS(10);

    // display normal on
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_REG_NORON);
    ST7789_UNSELECT();
    ST7789_DELAY_MS(10);

    // display on
    ST7789_SELECT();
    err |= ST7789_SendCmd(ST7789_REG_DISPON);
    ST7789_UNSELECT();
    ST7789_DELAY_MS(100);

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
disp_t ST7789_SetWindow(uint16_t ax_x0, uint16_t ax_y0, uint16_t ax_x1,
                               uint16_t ax_y1) {
    disp_t err = DISP_OK;
    uint8_t buf[4];

    ax_x0 += ST7789_XSTART;
    ax_x1 += ST7789_XSTART;
    ax_y0 += ST7789_YSTART;
    ax_y1 += ST7789_YSTART;

    // MSB first
    buf[0] = (uint8_t)(ax_x0 >> 8);
    buf[1] = (uint8_t)(ax_x0 & 0xFF);
    buf[2] = (uint8_t)(ax_x1 >> 8);
    buf[3] = (uint8_t)(ax_x1 & 0xFF);

    err |= ST7789_SendCmd(ST7789_REG_CASET);
    err |= ST7789_SendBuf(buf, 4);

    buf[0] = (uint8_t)(ax_y0 >> 8);
    buf[1] = (uint8_t)(ax_y0 & 0xFF);
    buf[2] = (uint8_t)(ax_y1 >> 8);
    buf[3] = (uint8_t)(ax_y1 & 0xFF);

    err |= ST7789_SendCmd(ST7789_REG_RASET);
    err |= ST7789_SendBuf(buf, 4);

    err |= ST7789_SendCmd(ST7789_REG_RAMWR);

    return err;
}

/**
 * @brief Fill screen with color
 * @param color RGB565 color
 * @retval disp_t -> display status code
 */
disp_t ST7789_FillScreen(uint16_t color) {
    disp_t err = DISP_OK;
    uint8_t data[2] = {(uint8_t)(color >> 8), (uint8_t)(color & 0xFF)};

    ST7789_SELECT();
    err |= ST7789_SetWindow(0, 0, ST7789_WIDTH - 1, ST7789_HEIGHT - 1);
    ST7789_DC_DATA();
    for (uint32_t i = 0; i < ST7789_WIDTH * ST7789_HEIGHT; i++) {
        err |= ST7789_SendBuf(data, 2);
    }
    ST7789_UNSELECT();

    return err;
}
