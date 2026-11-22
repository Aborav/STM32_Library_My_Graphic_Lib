#include "MGL.h"
#include "MGL_fonts/font_12x16.h"
#include "MGL_fonts/font_17x24.h"
#include "MGL_fonts/font_23x32.h"
#include "MGL_fonts/font_5x8.h"
#include "MGL_fonts/font_7x11.h"
#include <stdio.h>
#include <string.h>

static uint16_t mgl_err_var;

mgl_buf_type mgl_t;
/* MGL_err_var:
 -0b00000001 - clipping
 -0b00000010 - picture is clipping
 -0b00000100 - text is clipping
 -0b00001000 - widget is clipping
 -0b00010000 - empty structure pointer
 -0b00100000 - symbol quantity is out of range
 */

/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
inline void MGL_SetClr(uint16_t clr, mgl_buf_type *struc) {
    if (struc) {
        struc->clr = clr;
    }
}

////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
inline void MGL_SetBgClr(uint16_t bg_clr, mgl_buf_type *struc) {
    if (struc) {
        struc->bg_clr = bg_clr;
    }
}

////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
inline void MGL_SetCursor(uint8_t ax_x, uint8_t ax_y, mgl_buf_type *struc) {
    if (struc) {
        struc->x = ax_x;
        struc->y = ax_y;
    }
}

/**
 * @Brief Function to change text color
 * @Param[in] PrintFuncPtr -> another font print function
 * @Param[out] r -> text parameters structure
 */
inline void MGL_SetFont(void (*PrintFuncPtr)(const char *, mgl_buf_type *),
                        mgl_buf_type *struc) {
    if (struc && PrintFuncPtr) {
        struc->PrintFuncPtr = PrintFuncPtr;
    }
}

void MGL_DrawPixel(uint8_t ax_x, uint8_t ax_y, uint16_t color) {
    uint8_t clr[] = MGL_DISOLVE_COLOR(color);

    MGL_CS_SEL();
    MGL_SET_WIND(ax_x, ax_y, ax_x, ax_y);
    MGL_DC_DATA();
    MGL_SEND_DATA(clr, sizeof(clr));
    MGL_CS_UNSEL();
}

void MGL_FillRect(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                  uint16_t color) {
    uint8_t clr[] = MGL_DISOLVE_COLOR(color);
    uint32_t field = (ax_x1 - ax_x0 + 1) * (ax_y1 - ax_y0 + 1);

    MGL_CS_SEL();
    MGL_SET_WIND(ax_x0, ax_y0, ax_x1, ax_y1);
    MGL_DC_DATA();
    // for (uint16_t i = 0; i < FS; i++)
    while (field--) {
        MGL_SEND_DATA(clr, sizeof(clr));
    };
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawLine(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                  uint16_t color) {
#ifdef MGL_USE_CLIPPING
    if (ax_x0 > ax_x1 || ax_y0 > ax_y1 || ax_x1 > MGL_SCR_WIDTH - 1 ||
        ax_y1 > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
        return;
    }
#endif
    if (ax_x0 == ax_x1)
        MGL_DRAW_V_LINE(ax_x0, ax_y0, ax_y1, color);
    else if (ax_y0 == ax_y1)
        MGL_DRAW_H_LINE(ax_x0, ax_x1, ax_y0, color);
    else {
        int16_t dir_x;
        int16_t dir_y;
        int16_t er2;
        int16_t err;
        int16_t diff_x = (ax_x1 - ax_x0);
        int16_t diff_y = (ax_y1 - ax_y0);
        dir_x = (ax_x0 < ax_x1) ? 1 : -1;
        dir_y = (ax_y0 < ax_y1) ? 1 : -1;
        err = diff_x - diff_y;
        for (;;) {
            if (ax_x0 == ax_x1 && ax_y0 == ax_y1) {
                MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
                return;
            }
            MGL_DrawPixel(ax_x0, ax_y0, color);

            er2 = err << 1;
            if (er2 > -diff_y) {
                err -= diff_y;
                ax_x0 += dir_x;
            }
            if (er2 < diff_x) {
                err += diff_x;
                ax_y0 += dir_y;
            }
        }
    }
}

void MGL_DrawRect(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                  uint16_t color) {
#ifdef MGL_USE_CLIPPING
    if (ax_x0 > ax_x1 || ax_y0 > ax_y1 || ax_x1 > MGL_SCR_WIDTH - 1 ||
        ax_y1 > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
        return;
    }
#endif
    MGL_DRAW_H_LINE(ax_x0, ax_y0, ax_x1, color);
    MGL_DRAW_H_LINE(ax_x0, ax_y1, ax_x1, color);
    MGL_DRAW_V_LINE(ax_x0, ax_y0, ax_y1, color);
    MGL_DRAW_V_LINE(ax_x1, ax_y0, ax_y1, color);
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawRoundRect(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1,
                       uint8_t ax_y1, uint16_t color) {
#ifdef MGL_USE_CLIPPING
    if (ax_x0 > ax_x1 || ax_y0 > ax_y1 || ax_x1 > MGL_SCR_WIDTH - 1 ||
        ax_y1 > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
        return;
    }
#endif
    MGL_DRAW_V_LINE(ax_x0, ax_y0 + 2, ax_y1 - 2, color);
    MGL_DRAW_V_LINE(ax_x1, ax_y0 + 2, ax_y1 - 2, color);
    MGL_DRAW_H_LINE(ax_x0 + 2, ax_y0, ax_x1 - 2, color);
    MGL_DRAW_H_LINE(ax_x0 + 2, ax_y1, ax_x1 - 2, color);
    MGL_DrawPixel(ax_x0 + 1, ax_y0 + 1, color);
    MGL_DrawPixel(ax_x1 - 1, ax_y0 + 1, color);
    MGL_DrawPixel(ax_x1 - 1, ax_y1 - 1, color);
    MGL_DrawPixel(ax_x0 + 1, ax_y1 - 1, color);
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color) {
#ifdef MGL_USE_CLIPPING
    if (x - r < 0 || y - r < 0 || x + r > MGL_SCR_WIDTH - 1 ||
        y + r > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
        return;
    }
#endif
    int _x = 0;
    int _y = r;
    int delta = 1 - 2 * r;
    int error = 0;

    while (_y >= 0) {
        MGL_DrawPixel(x + _x, y + _y, color);
        MGL_DrawPixel(x + _x, y - _y, color);
        MGL_DrawPixel(x - _x, y + _y, color);
        MGL_DrawPixel(x - _x, y - _y, color);
        error = 2 * (delta + _y) - 1;
        if (delta < 0 && error <= 0) {
            ++_x;
            delta += 2 * _x + 1;
            continue;
        }
        error = 2 * (delta - _x) - 1;
        if (delta > 0 && error > 0) {
            --_y;
            delta += 1 - 2 * _y;
            continue;
        }
        ++_x;
        delta += 2 * (_x - _y);
        --_y;
    }

    //	//VERY HEAVY
    //	int16_t f = 1 - r;
    //	int16_t ddF_x = 1;
    //	int16_t ddF_y = -2 * r;
    //	int16_t ax_x1 = 0;
    //	int16_t ax_y1 = r;
    //
    //	MGL_DrawPixel(x, y + r, color);
    //	MGL_DrawPixel(x, y - r, color);
    //	MGL_DrawPixel(x + r, y, color);
    //	MGL_DrawPixel(x - r, y, color);

    //	while (ax_x1 < ax_y1) {
    //			if(f >= 0) {
    //					ax_y1--;
    //					ddF_y += 2;
    //					f += ddF_y;
    //			}
    //			ax_x1++;
    //			ddF_x += 2;
    //			f += ddF_x;
    //			MGL_DrawPixel(x + ax_x1, y + ax_y1,color);
    //			MGL_DrawPixel(x - ax_x1, y + ax_y1,color);
    //			MGL_DrawPixel(x + ax_x1, y - ax_y1,color);
    //			MGL_DrawPixel(x - ax_x1, y - ax_y1,color);
    //			MGL_DrawPixel(x + ax_y1, y + ax_x1,color);
    //			MGL_DrawPixel(x - ax_y1, y + ax_x1,color);
    //			MGL_DrawPixel(x + ax_y1, y - ax_x1,color);
    //			MGL_DrawPixel(x - ax_y1, y - ax_x1,color);
    //	}
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_FillCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color) {
#ifdef MGL_USE_CLIPPING
    if (x - r < 0 || y - r < 0 || x + r > MGL_SCR_WIDTH - 1 ||
        y + r > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
        return;
    }
#endif
    int _x = 0;
    int _y = r;
    int delta = 1 - 2 * r;
    int error = 0;

    while (_y >= 0) {
        MGL_DrawLine(x + _x, y - _y, x + _x, y + _y, color);
        MGL_DrawLine(x - _x, y - _y, x - _x, y + _y, color);
        error = 2 * (delta + _y) - 1;
        if (delta < 0 && error <= 0) {
            ++_x;
            delta += 2 * _x + 1;
            continue;
        }
        error = 2 * (delta - _x) - 1;
        if (delta > 0 && error > 0) {
            --_y;
            delta += 1 - 2 * _y;
            continue;
        }
        ++_x;
        delta += 2 * (_x - _y);
        --_y;
    }
    //	int16_t f = 1 - r;
    //	int16_t ddF_x = 1;
    //	int16_t ddF_y = -2 * r;
    //	int16_t ax_x1 = 0;
    //	int16_t ax_y1 = r;

    //	MGL_DrawHLineW(x-r,y,2*struc+1,color);
    //	while (ax_x1 < ax_y1) {
    //			if(f >= 0) {
    //					ax_y1--;
    //					ddF_y += 2;
    //					f += ddF_y;
    //			}
    //			ax_x1++;
    //			ddF_x += 2;
    //			f += ddF_x;
    //			MGL_DrawHLineW(x - ax_x1, y + ax_y1, ax_x1*2+1, color);
    //			MGL_DrawHLineW(x - ax_x1, y - ax_y1, ax_x1*2+1, color);
    //			MGL_DrawHLineW(x - ax_y1, y + ax_x1, ax_y1*2+1, color);
    //			MGL_DrawHLineW(x - ax_y1, y - ax_x1, ax_y1*2+1, color);
    //	}
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawRomb(uint8_t x, uint8_t y, uint8_t r, uint16_t color) {
#ifdef MGL_USE_CLIPPING
    if (x - r < 0 || y - r < 0 || x + r > MGL_SCR_WIDTH - 1 ||
        y + r > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_FIG);
        return;
    }
#endif
    x += r;
    y += r;
    for (uint8_t i = 0; i <= r; i++) {
        MGL_DrawPixel(x + i, (y + r) - i, color);
        MGL_DrawPixel(x + i, (y - r) + i, color);
        MGL_DrawPixel(x - i, (y + r) - i, color);
        MGL_DrawPixel(x - i, (y - r) + i, color);
    }
}
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

// PICTURE
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief functions draws BMP monochrome
 * first 2 elements of array - width and height
 * SET X & Y by: MGL_SetCursor(x,y,&mgl_t)
 * SET COLOR BY: MGL_SetColor(x,y,&mgl_t)
 * @param[in] *array - ptr of array
 * @Param[in/out] *struc -> structure pointer
 */
void MGL_DrawArray(const uint8_t *array, mgl_buf_type *struc) {
    if (!struc || !array) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

    uint16_t array_width = *(array);      // arrangle limits
    uint16_t array_height = *(array + 1); // arrangle limits

#ifdef MGL_USE_CLIPPING
    if (array_width > MGL_SCR_WIDTH - 1 || array_height > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_BMP);
        return;
    }
#endif

    uint8_t clr[] = MGL_DISOLVE_COLOR(struc->clr);
    uint8_t bg_clr[] = MGL_DISOLVE_COLOR(struc->bg_clr);
    uint8_t x = struc->x;
    uint8_t y = struc->y;
    uint8_t raws_amount = array_height / 8; // printing chunks amount

    MGL_CS_SEL();
    for (uint8_t k = 0; k < raws_amount; k++) {
        MGL_SET_WIND(x, y + 8 * k, x + array_width - 1, y + 7 + 8 * k);
        MGL_DC_DATA();
        for (uint8_t j = 0; j < 8; j++) {
            for (uint8_t i = 0; i < array_width; i++) {
                if (*(array + (i + k * array_width)) & 1 << j) {
                    MGL_SEND_DATA(clr, sizeof(clr));
                } else {
                    MGL_SEND_DATA(bg_clr, sizeof(bg_clr));
                }
            }
        }
    }
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief functions draws color BMP
 * SET X & Y by: MGL_SetCursor(x,y,&mgl_t)
 * first 2 elements of array - width and height
 * function prints area by chunks (BMP_BUFF_SIZE)
 * @param[in] *array -> ptr of array
 * @param[in] *struc -> mgl common structure
 */
void MGL_DrawColorArray(const uint16_t *array, const mgl_buf_type *struc) {
    if (struc == 0 || array == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

    uint16_t array_width = *(array + 1); // arrangle limits
    uint16_t array_height = *(array);    // arrangle limits

#ifdef MGL_USE_CLIPPING
    if (array_width > MGL_SCR_WIDTH - 1 || array_height > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_BMP);
        return;
    }
#endif

    uint8_t x = struc->x;
    uint8_t y = struc->y;
    uint16_t pix_buffer[BMP_BUFF_SIZE]; // Pixel buffer (16 bits per pixel)
    // color is 16 bit, but we can send only 8 bit array
    uint8_t *clr_buf_ptr = (uint8_t *)&pix_buffer;
    uint16_t nb = ((uint16_t)array_height * array_width) /
                  BMP_BUFF_SIZE; // Work out the number whole buffers to send

    MGL_CS_SEL();
    MGL_SET_WIND(x, y, x + array_width - 1, y + array_height - 1);
    MGL_DC_DATA();
    // Fill and send "nb" buffers to display
    for (uint8_t i = 0; i < nb; i++) {
        for (uint8_t j = 0; j < BMP_BUFF_SIZE; j++) {
            *(pix_buffer + j) = *(array + (i * BMP_BUFF_SIZE + j +
                                           2)); // save in buffer frame chunk
        }
        MGL_SEND_DATA(clr_buf_ptr, BMP_BUFF_SIZE * 2); // flush it to display
    }
    // Work out number of pixels not yet sent
    uint16_t np = ((uint16_t)array_height * array_width) % BMP_BUFF_SIZE;

    // Send any partial buffer left over
    if (np) {
        for (uint8_t i = 0; i < np; i++) {
            *(pix_buffer + i) = *(array + (nb * BMP_BUFF_SIZE + i + 2));
            MGL_SEND_DATA(clr_buf_ptr, np);
        }
    }
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

// TEXT
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
static void MGL_PrintChar_5x8(uint8_t chr, uint8_t x, uint8_t y,
                              const mgl_buf_type *struc) {
    if (struc == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
    }

    if (chr > 127) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_NOT_SUPP_SYMB);
        return;
    }
    uint8_t clr[] = MGL_DISOLVE_COLOR(struc->clr);
    uint8_t bg_clr[] = MGL_DISOLVE_COLOR(struc->bg_clr);

    MGL_CS_SEL();
    MGL_SET_WIND(x, y, x + FONT_5x8_WIDTH - 1, y + FONT_5x8_HEIGHT - 1);
    MGL_DC_DATA();
    for (uint8_t j = 0; j < FONT_5x8_HEIGHT; j++) {
        for (uint8_t i = 0; i < FONT_5x8_WIDTH; i++) {
            if (*(font_5x8 + ((chr - 32) * FONT_5x8_WIDTH) + i) & 1 << j) {
                MGL_SEND_DATA(clr, sizeof(clr));
            } else {
                MGL_SEND_DATA(bg_clr, sizeof(bg_clr));
            }
        }
    }
    MGL_CS_UNSEL();
    // FillRect(x+FONT_5x8_WIDTH,y,FONT_5x8_SPACING,FONT_5x8_HEIGHT,bg_color);
    // // clear SPACING between symbols
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
static void MGL_PrintChar_5x8_Resize(uint8_t chr, uint8_t size, uint8_t x,
                                     uint8_t y, const mgl_buf_type *struc) {
    if (struc == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
    }
    if (chr > 127) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_NOT_SUPP_SYMB);
        return;
    }

    for (uint8_t j = 0; j < FONT_5x8_HEIGHT; j++) {
        for (uint8_t i = 0; i < FONT_5x8_WIDTH; i++) {
            if (*(font_5x8 + (chr * FONT_5x8_WIDTH) + i) & 1 << j) {
                MGL_FillRect(x + size * i, y + size * j, x + size, y + size,
                             struc->clr);
            } else {
                MGL_FillRect(x + size * i, y + size * j, x + size, y + size,
                             struc->bg_clr);
            }
        }
    }
}
// FillRect(x+FONT_5x8_WIDTH*size,y,1*size,(FONT_5x8_HEIGHT)*size,bg_color);//
// clear SPACING between symbols
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
static void MGL_PrintChar_7x11(uint8_t chr, uint8_t x, uint8_t y,
                               const mgl_buf_type *struc) {
    if (struc == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
    }

    if (chr < 32) {
        chr = 32;
    }
    if (chr > 127) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_NOT_SUPP_SYMB);
        return;
    }

    uint8_t clr[] = MGL_DISOLVE_COLOR(struc->clr);
    uint8_t bg_clr[] = MGL_DISOLVE_COLOR(struc->bg_clr);

    MGL_CS_SEL();
    MGL_SET_WIND(x, y, x + FONT_7x11_WIDTH - 1, y + FONT_7x11_HEIGHT - 1);
    MGL_DC_DATA();
    for (uint8_t j = 0; j < FONT_7x11_HEIGHT; j++) {
        for (uint8_t i = 0; i < FONT_7x11_WIDTH; i++) {
            if (*(font_7x11 + (chr - 32) * FONT_7x11_HEIGHT + j) & 1 << i) {
                MGL_SEND_DATA(clr, sizeof(clr));
            } else {
                MGL_SEND_DATA(bg_clr, sizeof(bg_clr));
            }
        }
    }
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
static void MGL_PrintChar_12x16(uint8_t chr, uint8_t x, uint8_t y,
                                const mgl_buf_type *struc) {
    if (struc == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
    }

    uint8_t clr[] = MGL_DISOLVE_COLOR(struc->clr);
    uint8_t bg_clr[] = MGL_DISOLVE_COLOR(struc->bg_clr);
    char char_addr;

    if (chr < 32) {
        chr = 32;
    }
    if (chr > 90) {

        char_addr = 0;
    } else {
        char_addr = *(font_12x16_ptr + (chr - 32));
    }

    for (uint8_t k = 0; k < 2; k++) {
        MGL_CS_SEL();
        MGL_SET_WIND(x, y + 8 * k, x + FONT_12x16_WIDTH - 1, y + 7 + 8 * k);
        MGL_DC_DATA();
        for (uint8_t j = 0; j < 8; j++) {
            for (uint8_t i = 0; i < FONT_12x16_WIDTH; i++) {
                if (*(font_12x16 + (char_addr * FONT_12x16_WIDTH * 2 + i +
                                    k * FONT_12x16_WIDTH)) &
                    1 << j) {
                    MGL_SEND_DATA(clr, sizeof(clr));
                } else {
                    MGL_SEND_DATA(bg_clr, sizeof(bg_clr));
                }
            }
        }
    }
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
static void MGL_PrintChar_17x24(uint8_t chr, uint8_t x, uint8_t y,
                                const mgl_buf_type *struc) {
    if (struc == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
    }

    uint8_t clr[] = MGL_DISOLVE_COLOR(struc->clr);
    uint8_t bg_clr[] = MGL_DISOLVE_COLOR(struc->bg_clr);

    if (chr < 32) {
        chr = 32;
    }
    char char_pointer;
    if (chr > 87) {
        char_pointer = 0;
    } else {
        char_pointer = *(font_17x24_ptr + (chr - 32));
    }
    for (uint8_t k = 0; k < 3; k++) {
        MGL_CS_SEL();
        MGL_SET_WIND(x, y + 8 * k, x + FONT_17x24_WIDTH - 1, y + 7 + 8 * k);
        MGL_DC_DATA();
        for (uint8_t j = 0; j < 8; j++) {
            for (uint8_t i = 0; i < FONT_17x24_WIDTH; i++) {
                if (*(font_17x24 + (char_pointer * FONT_17x24_WIDTH * 3 + i +
                                    k * FONT_17x24_WIDTH)) &
                    1 << j) {
                    MGL_SEND_DATA(clr, sizeof(clr));
                } else {
                    MGL_SEND_DATA(bg_clr, sizeof(bg_clr));
                }
            }
        }
    }
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
static void MGL_PrintChar_23x32(uint8_t chr, uint8_t x, uint8_t y,
                                const mgl_buf_type *struc) {
    if (struc == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
    }

    uint8_t clr[] = MGL_DISOLVE_COLOR(struc->clr);
    uint8_t bg_clr[] = MGL_DISOLVE_COLOR(struc->bg_clr);

    if (chr < 32) {
        chr = 32;
    }
    char char_pointer;
    if (chr > 87) {
        char_pointer = 0;
    } else {
        char_pointer = *(font_23x32_ptr + (chr - 32));
    }
    for (uint8_t k = 0; k < 4; k++) {
        MGL_CS_SEL();
        MGL_SET_WIND(x, y + 8 * k, x + FONT_23x32_WIDTH - 1, y + 7 + 8 * k);
        MGL_DC_DATA();
        for (uint8_t j = 0; j < 8; j++) {
            for (uint8_t i = 0; i < FONT_23x32_WIDTH; i++) {
                if (*(font_23x32 + (char_pointer * FONT_23x32_WIDTH * 4 + i +
                                    k * FONT_23x32_WIDTH)) &
                    1 << j) {
                    MGL_SEND_DATA(clr, sizeof(clr));
                } else {
                    MGL_SEND_DATA(bg_clr, sizeof(bg_clr));
                }
            }
        }
    }
    MGL_CS_UNSEL();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief print string with 5x8 font
 * @param[in] str pointer to printed string
 * @param[in] x axis X (from left to right)
 * @param[in] y axis Y (from up to down)
 */
void MGL_PrintStr_5x8(const char *str, mgl_buf_type *struc) {
    if (struc == 0 || str == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

#ifdef MGL_USE_CLIPPING
    if (struc->y + FONT_5x8_HEIGHT > MGL_SCR_HEIGHT) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
        return;
    }
#endif
    uint8_t shift =
        FONT_5x8_WIDTH + FONT_5x8_SPACING; // calculate distance to next symbol
    while (*str) {
        MGL_PrintChar_5x8(*str++, struc->x, struc->y,
                          struc); // print next symbol
        struc->x += shift;
#ifdef MGL_USE_CLIPPING
        // next symbol X + symbol width > screen resolution -> stop
        if (struc->x > MGL_SCR_WIDTH - 1 - shift) {
            return;
        }
#endif
    };
    struc->x += shift; // next symbol position
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief print string with different size of 5x8 font
 *Function uses pixel print instead of
 *MGL color pushing
 * @param[in] str pointer to printed string
 * @param[in] size more size -> bigger font
 * @param[in] x axis X (from left to right)
 * @param[in] y axis Y (from up to down)
 */
void MGL_PrintStr_5x8_Resize(const char *str, uint8_t size,
                             mgl_buf_type *struc) {
    if (struc == 0 || str == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

    uint8_t shift =
        size * (FONT_5x8_WIDTH +
                FONT_5x8_SPACING); // calculate distance to next symbol

    while (*str) {
        MGL_PrintChar_5x8_Resize(*str++, size, struc->x, struc->y,
                                 struc); // print next symbol
        struc->x += shift;
#ifdef MGL_USE_CLIPPING
        // next symbol X + symbol width > screen resolution -> stop print
        if (struc->x > MGL_SCR_WIDTH - 1 - shift) {
            MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
            return;
        }
#endif
    };
    struc->x += shift;
    ; // next symbol position
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief print string with 7ax_x11 font
 * @param[in] str pointer to printed string
 * @param[in] x axis X (from left to right)
 * @param[in] y axis Y (from up to down)
 */
void MGL_PrintStr_7x11(const char *str, mgl_buf_type *struc) {
    if (struc == 0 || str == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

#ifdef MGL_USE_CLIPPING
    if (struc->y + FONT_7x11_HEIGHT > MGL_SCR_HEIGHT) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
        return;
    }
#endif
    uint8_t shift = FONT_7x11_WIDTH +
                    FONT_7x11_SPACING; // calculate distance to next symbol

    while (*str) {
        MGL_PrintChar_7x11(*str++, struc->x, struc->y,
                           struc); // print next symbol
        struc->x += shift;
#ifdef MGL_USE_CLIPPING
        // next symbol X + symbol width > screen resolution -> stop print
        if (struc->x > MGL_SCR_WIDTH - 1 - shift) {
            MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
            return;
        }
#endif
    };
    struc->x += shift; // to shift global cursor
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief print string with 12ax_x16 font (seven segment)
 * @param[in] str pointer to printed string
 * @param[in] x axis X (from left to right)
 * @param[in] y axis Y (from up to down)
 */
void MGL_PrintStr_12ax_x16(const char *str, mgl_buf_type *struc) {
    if (struc == 0 || str == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

#ifdef MGL_USE_CLIPPING
    if (struc->y + FONT_12x16_HEIGHT > MGL_SCR_HEIGHT) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
        return;
    }
#endif
    uint8_t shift = FONT_12x16_WIDTH +
                    FONT_12x16_SPACING; // calculate distance to next symbol
    uint8_t symb_buf;

    while (*str) {
        symb_buf = *str++;
        if (symb_buf == '.') {
            struc->x += FONT_12x16_COMMA_SPACING; // for print float fucntion
        } else {
            MGL_PrintChar_12x16(symb_buf, struc->x, struc->y,
                                struc); // print next symbol
            struc->x += shift;
        }
#ifdef MGL_USE_CLIPPING
        // next symbol X + symbol width > screen resolution -> stop print
        if (struc->x > MGL_SCR_WIDTH - 1 - shift) {
            MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
            return;
        }
#endif
    };
    struc->x += shift; // to shift global cursor
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief print string with 17x24 font (seven segment)
 * @param[in] str pointer to printed string
 * @param[in] x axis X (from left to right)
 * @param[in] y axis Y (from up to down)
 */
void MGL_PrintStr_17x24(const char *str, mgl_buf_type *struc) {
    if (struc == 0 || str == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

#ifdef MGL_USE_CLIPPING
    if (struc->y + FONT_17x24_HEIGHT > MGL_SCR_HEIGHT) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
        return;
    }
#endif
    uint8_t shift = FONT_17x24_WIDTH +
                    FONT_17x24_SPACING; // calculate distance to next symbol
    uint8_t symb_buf;

    while (*str) {
        symb_buf = *str++;
        if (symb_buf == '.') {
            struc->x += FONT_17x24_COMMA_SPACING; // for print float fucntion
        } else {
            MGL_PrintChar_17x24(symb_buf, struc->x, struc->y,
                                struc); // print next symbol
            struc->x += shift;
        }
#ifdef MGL_USE_CLIPPING
        // next symbol X + symbol width > screen resolution -> stop print
        if (struc->x > MGL_SCR_WIDTH - 1 - shift) {
            MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
            return;
        }
#endif
    };
    struc->x += shift; // to shift global cursor
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief print string with 23x32 font (seven segment)
 * @param[in] str pointer to printed string
 * @param[in] x axis X (from left to right)
 * @param[in] y axis Y (from up to down)
 */
void MGL_PrintStr_23x32(const char *str, mgl_buf_type *struc) {
    if (struc == 0 || str == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }

#ifdef MGL_USE_CLIPPING
    if (struc->y + FONT_23x32_HEIGHT > MGL_SCR_HEIGHT) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
        return;
    }
#endif
    uint8_t shift = FONT_23x32_WIDTH +
                    FONT_23x32_SPACING; // calculate distance to next symbol
    uint8_t symb_buf;

    while (*str) {
        symb_buf = *str++;
        if (symb_buf == '.') {
            struc->x += FONT_23x32_COMMA_SPACING; // for print float fucntion
        } else {
            MGL_PrintChar_23x32(symb_buf, struc->x, struc->y,
                                struc); // print next symbol
            struc->x += shift;
        }
#ifdef MGL_USE_CLIPPING
        // next symbol X + symbol width > screen resolution -> stop print
        if (struc->x > MGL_SCR_WIDTH - 1 - shift) {
            MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_TEXT);
            return;
        }
#endif
    };
    struc->x += shift; // to shift global cursor
}

/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
void MGL_PrintStr(const char *str, mgl_buf_type *struc) {
    if (str && struc->PrintFuncPtr) {
        struc->PrintFuncPtr(str, struc);
    }
}

/**
 * @brief draw vertical progress bar\
 * progress from down to up
 * @param[in] struct bar_gr pointer
 */
void MGL_DrawBar(mgl_bar_gr_type *bar) {
    if (bar == 0) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_EMPTY_PTR);
        return;
    }
#ifdef MGL_USE_CLIPPING
    if (bar->x + bar->width > MGL_SCR_WIDTH - 1 ||
        bar->y + bar->length > MGL_SCR_HEIGHT - 1) {
        MGL_SET_ERR(mgl_err_var, MGL_ERR_CLIPP_WIDG);
        return;
    }
#endif
    uint32_t bar_height;

    if (*bar->num > bar->num_max) {
        bar_height = bar->length - 2;
    } else {
        // bar_height= bar->num * ((bar->length-2) / bar->num_max);
        bar_height = (*bar->num * 1000) / bar->num_max;
        bar_height = (bar->length - 2) * bar_height;
        bar_height /= 1000;
    }
    MGL_DRAW_RECT_WH(bar->x, bar->y, bar->width, bar->length,
                     bar->stroke_color);
    MGL_FILL_RECT_WH(bar->x + 1, bar->y + 1, bar->width - 2,
                     bar->length - bar_height - 2, bar->bg_color);
    MGL_FILL_RECT_WH(bar->x + 1, bar->y + 1 - 2 + bar->length - bar_height,
                     bar->width - 2, bar_height, bar->color);
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/*
 //graph arguments
 #define GRAPH_X 7
 #define GRAPH_Y 25
 #define GRAPH_width 146
 #define GRAPH_height 75
 #define GRAPH_BG_COLOR MGL_BLACK
 #define GRAPH_STROKE_COLOR MGL_LIGHTGREY
 #define GRAPH_NUM1_COLOR 0x7BFF
 #define GRAPH_NUM2_COLOR 0xFBEF
 */
// void MGL_DrawGraph(uint8_t *start_flag,float num1,uint8_t num1_max,float
// num2,uint8_t num2_max)
//{
//   if ((GRAPH_Y+GRAPH_HEIGHT-1)>MGL_SCR_HEIGHT ||
//   (GRAPH_X+GRAPH_WIDTH-1)>MGL_SCR_WIDTH) return;
//
//   static uint8_t counter;
//	uint8_t strips_quantity5;
//	uint8_t strips_quantitax_y10;
//
//   if (*start_flag) {
//     *start_flag=0;
//     counter=0;
//     MGL_FillRect_WH(GRAPH_X,GRAPH_Y,GRAPH_WIDTH,GRAPH_HEIGHT,GRAPH_BG_COLOR);
//     MGL_DrawHLine_W(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT,GRAPH_WIDTH,GRAPH_STROKE_COLOR);
//     //y axis
//     MGL_DrawVLine_H(GRAPH_X+6,GRAPH_Y,GRAPH_HEIGHT,GRAPH_STROKE_COLOR);
//     //x axis
//	  if (num1_max>=num2_max) {
//		  strips_quantity5=(uint8_t)(num1_max/5); //4
//		  strips_quantitax_y10=(uint8_t)(num1_max/10); //2
//     } else {
//       strips_quantity5=(uint8_t)(num2_max/5); //4
//       strips_quantitax_y10=(uint8_t)(num2_max/10); //2
//     }
//
//     for (uint8_t i=1;i<=strips_quantitax_y10;i++) {
//       uint8_t strip_10=(uint8_t)(10*i* ((GRAPH_HEIGHT) / num1_max));
//       MGL_DrawHLine_W(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT-strip_10,6,GRAPH_STROKE_COLOR);
//       //y axis
//     }
//     for (uint8_t j=1;j<=strips_quantity5;j++) {
//       uint8_t strip_5=(uint8_t)(5*j* ((GRAPH_HEIGHT) / num1_max));
//       MGL_DrawHLine_W(GRAPH_X+3,GRAPH_Y+GRAPH_HEIGHT-strip_5,3,GRAPH_STROKE_COLOR);
//       //y axis
//     }
//   }
//	if (counter>(GRAPH_WIDTH-10)) {
//     counter=0;
//	MGL_FillRect_WH(GRAPH_X+7,GRAPH_Y,GRAPH_WIDTH-7,GRAPH_HEIGHT,GRAPH_BG_COLOR);
//     MGL_DrawHLine_W(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT,GRAPH_WIDTH,GRAPH_STROKE_COLOR);
//     //y axis
//	} else counter++;
//	if (num1<0) num1=0;
//	if (num1>num1_max) num1=(float)num1_max;
//	if (num2<0) num2=0;
//	if (num2>num2_max) num2=(float)num2_max;
//	uint8_t num2_length =(num2_max*GRAPH_HEIGHT)/num1_max;
//	uint8_t num1_barMGL_height = (uint8_t)(num1 * ((GRAPH_HEIGHT) /
// num1_max)); //return (x - in_min) * (out_max - out_min) / (in_max -
// in_min) + out_min; 	uint8_t num2_barMGL_height = (uint8_t)(num2 *
// ((num2_length) / num2_max));
//	MGL_DrawPixel(6+1+GRAPH_X+counter,GRAPH_Y+GRAPH_HEIGHT-num1_barMGL_height,GRAPH_NUM1_COLOR);
//	MGL_DrawPixel(6+1+GRAPH_X+counter,GRAPH_Y+GRAPH_HEIGHT-num2_barMGL_height,GRAPH_NUM2_COLOR);
//