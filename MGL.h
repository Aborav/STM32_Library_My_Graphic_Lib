#ifndef __MGL_H__
#define __MGL_H__

/*
 MY GRAPHIC LIBRARY

 FEATURES:
 -main purpose of the library is low flash usage
 -the library can be connected to different color displays by means of drivers
 -function pointers save flash
 -two implementations of circle functions: one eats 1000 kB
 -in PrintString functions for 12_x16/17x24/23x32 pixels print comma by yourself
 -12x16 font -> only letters and digits
 -17x24 font -> only digits
 -23x32 font -> only digits
 -if you try to print  with fonts 12x15/17x24/23x32 an unsupport symbol you will
    see spacing or garbage from memory

 HOW TO USE:
 -define driver functions: CS/DC/SetWindow/SendCmd/SendData
 -choose screen resolution
 -program flow
 int main(){
    MGL_DriverInit();
    MGL_FillScreen(COLOR_BLACK);

    //String
    MGL_SET_FONT(FONT_5x7_FP);
    MGL_SET_CLR(COLOR_WHITE);
    MGL_SET_BG_CLR(COLOR_BLACK)
    MGL_SET_CURSOR(0,0);
    MGL_PRINT_STRING("Hello World!");

    //Figures
    MGL_DrawCircle(80, 60, 10, COLOR_RED);
    MGL_DrawPixel(80, 60, COLOR_RED);
    ...
 }

 TO DO:
 -make slider
 -make button
 -add SanFrancisco analog (font)
 -finish graph function, for 1 value
 -font 12x15/17x24/23x32 make unsupport symbol protection
 # MGL
- Проверить 
```c
if (r == NULL) {
    MGL_SetErr(&mgl_err_var, MGL_ERR_NULL_PTR);
    return;
}
if (r->PrintFuncPtr == NULL) {
    MGL_SetErr(&mgl_err_var, MGL_ERR_FUNC_PTR_NULL);
    return;
}
```
- Проверить, чтоб объявленные массивы были обнулены в начале функций
- Общая функция для PrintString
- перевод строки после \
- график доделать (два варианта, динамический и статический)
- const везде где только можно, static const
- разные имена структур и типов структур, одинаковые это плохо

# MGL
Remove itoa/reverse
Printuit8 remove symb_quant from doxygen
Remove ///< in comments
 */

// Includes
////////////////////////////////////////////////////////
#include "color565.h"
#include "main.h"
// #include "Drivers/ST7735/st7735.h"
#include "Drivers/ST7789/st7789.h"

#ifdef __cplusplus
extern "C" {
#endif

/*--------------------DEFINES-----------------------*/
// Driver
#define MGL_DRIV ST7789
// #define MGL_DRIV ST7735

// Redefine low level functions
#define MGL_CS_SEL() ST7789_SELECT()
#define MGL_CS_UNSEL() ST7789_UNSELECT()
#define MGL_DC_DATA() ST7789_DC_DATA()
#define MGL_DC_CMD() ST7789_DC_CMD()
#define MGL_SEND_CMD(cmd) ST7789_SendCmd(cmd)
#define MGL_SEND_DATA(buf, size) ST7789_SendBuf(buf, size)
#define MGL_SET_WIND(ax_x0, ax_y0, ax_x1, ax_y1) ST7789_SetWindow(ax_x0, ax_y0, ax_x1, ax_y1)
#define MGL_DRIVER_INIT() ST7789_Init()

// Screen resolution
#define MGL_SCR_WIDTH ST7789_WIDTH
#define MGL_SCR_HEIGHT ST7789_HEIGHT

// Out of display rangle protection
#define MGL_USE_CLIPPING

// BMP buffer size, usage of RAM in the function
#define BMP_BUFF_SIZE 64U

// Fonts defines
#define FONT_5x8_FP MGL_PrintStr_5x8
#define FONT_7ax_x11_FP MGL_PrintStr_7ax_x11
#define FONT_12ax_x16_FP MGL_PrintStr_12ax_x16
#define FONT_17x24_FP MGL_PrintStr_17x24
#define FONT_23x32_FP MGL_PrintStr_23x32

#define FONT_5x8_WIDTH 5U
#define FONT_5x8_HEIGHT 8U
#define FONT_5x8_SPACING 1U

#define FONT_7x11_WIDTH 7U
#define FONT_7x11_HEIGHT 11U
#define FONT_7x11_SPACING 2U

#define FONT_12x16_WIDTH 12U
#define FONT_12x16_HEIGHT 16U
#define FONT_12x16_SPACING 2U
#define FONT_12x16_COMMA_SPACING 6U

#define FONT_17x24_WIDTH 17U
#define FONT_17x24_HEIGHT 24U
#define FONT_17x24_SPACING 2U
#define FONT_17x24_COMMA_SPACING 6U

#define FONT_23x32_WIDTH 23U
#define FONT_23x32_HEIGHT 32U
#define FONT_23x32_SPACING 3U
#define FONT_23x32_COMMA_SPACING 6U

// Errors mgl_err_var
#define MGL_ERR_CLIPP_FIG 0             // figure clipping
#define MGL_ERR_CLIPP_BMP 1             // bit map clipping
#define MGL_ERR_CLIPP_TEXT 2            // text clipping
#define MGL_ERR_CLIPP_WIDG 3            // widget clipping
#define MGL_ERR_EMPTY_PTR 4             // empty structure pointer
#define MGL_ERR_SYMB_QUANT_OOR 5        // symbol quantity is out of range
#define MGL_ERR_FUNC_PTR_NULL 6         // print function pointer = 0
#define MGL_ERR_NOT_ENOUGH_SYMB_QUANT 7 // variable was cut before printing
#define MGL_ERR_NOT_SUPP_SYMB 8         // function doens't support this symbol

/*--------------------TYPES-----------------------*/

// bar graph structure
typedef struct mgl_bar_gr_type {
    uint16_t *num;         ///< pointer to a value
    uint16_t num_max;      ///< top of a bar graph
    uint8_t x;             ///< x axis
    uint8_t y;             ///< y axis
    uint8_t width;         ///< width in pixels
    uint8_t length;        ///< length in pixels
    uint16_t color;        ///< color of internal area
    uint16_t bg_color;     ///< background color
    uint16_t stroke_color; ///< stroke color
} mgl_bar_gr_type;

// text parameters structure
typedef struct mgl_buf_type mgl_buf_type;
struct mgl_buf_type {
    uint16_t clr;    ///< buffer color
    uint16_t bg_clr; ///< buffer background color
    uint8_t x;       ///< x axis
    uint8_t y;       ///< y axis
    void (*PrintFuncPtr)(
        const char *str,
        mgl_buf_type *struc); ///< function pointer for printing (fonts change)
};
extern mgl_buf_type mgl_t;

/*--------------------MACROS-----------------------*/

#define MGL_DISOLVE_COLOR(clr)                                                 \
    { *((uint8_t *)&(clr) + 1), *(uint8_t *)&(clr) }
#define MGL_SET_ERR(var_ptr,err) (var_ptr) |= (1 << (err))

#define MGL_SET_CLR(color) (mgl_t.clr = (uint16_t)(color))
#define MGL_SET_BG_CLR(color) (mgl_t.bg_clr = (uint16_t)(color))
#define MGL_SET_CURSOR(x_axis, y_axis)                                         \
    do {                                                                       \
        mgl_t.x = (uint8_t)(x_axis);                                           \
        mgl_t.y = (uint8_t)(y_axis);                                           \
    } while (0)
#define MGL_SET_FONT(f_ptr) MGL_SetFont((f_ptr), &mgl_t)

#define MGL_FILL_SCREEN(clr)                                                   \
    MGL_FillRect(0, 0, MGL_SCR_WIDTH - 1, MGL_SCR_HEIGHT - 1, (clr))
#define MGL_DRAW_H_LINE(ax_x0, y, ax_x1, clr) MGL_FillRect(ax_x0, y, ax_x1, y, clr)
#define MGL_DRAW_V_LINE(x, ax_y0, ax_y1, clr) MGL_FillRect(x, ax_y0, x, ax_y1, clr)
#define MGL_DRAW_H_Line_W(x, y, w, clr) MGL_FillRect(x, y, (x) + (w) - 1, y, clr)
#define MGL_DRAW_V_Line_H(x, y, h, clr) MGL_FillRect(x, y, x, (y) + (h) - 1, clr)
#define MGL_FILL_RECT_WH(x, y, w, h, clr)                                      \
    MGL_FillRect(x, y, (x) + (w) - 1, (y) + (h) - 1, clr)
#define MGL_DRAW_RECT_WH(x, y, w, h, clr)                                      \
    MGL_DrawRect(x, y, (x) + (w) - 1, (y) + (h) - 1, clr)
#define MGL_DRAW_ROUND_RECT_WH(x, y, w, h, clr)                                \
    MGL_DrawRoundRect(x, y, (x) + (w) - 1, (y) + (h) - 1, clr)
#define MGL_ROUND(x) ((x) >= 0 ? (uint8_t)((x) + 0.5) : (uint8_t)((x) - 0.5))
#define MGL_RGB565(r, g, b)                                                    \
    ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3))

/*--------------------FUNCTIONS-----------------------*/

void MGL_SetClr(uint16_t clr, mgl_buf_type *struc);
void MGL_SetBgClr(uint16_t bg_clr, mgl_buf_type *struc);
void MGL_SetCursor(uint8_t ax_x, uint8_t ax_y, mgl_buf_type *struc);

// Figures
void MGL_DrawPixel(uint8_t ax_x, uint8_t ax_y, uint16_t color);
void MGL_FillRect(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                  uint16_t color);
void MGL_DrawLine(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                  uint16_t color);
void MGL_DrawRect(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                  uint16_t color);
void MGL_DrawRoundRect(uint8_t ax_x0, uint8_t ax_y0, uint8_t ax_x1, uint8_t ax_y1,
                       uint16_t color);
void MGL_DrawCircle(uint8_t ax_x, uint8_t ax_y, uint8_t rad, uint16_t color);
void MGL_FillCircle(uint8_t ax_x, uint8_t ax_y, uint8_t rad, uint16_t color);
void MGL_DrawRomb(uint8_t ax_x, uint8_t ax_y, uint8_t rad, uint16_t color);

// BMP
void MGL_DrawArray(const uint8_t *array, mgl_buf_type *struc);
void MGL_DrawColorArray(const uint16_t *array, const mgl_buf_type *struc);

// Text
void MGL_PrintStr_5x8(const char *str, mgl_buf_type *struc);
void MGL_PrintStr_5x8_Resize(
    const char *str, uint8_t size,
    mgl_buf_type *struc);
void MGL_PrintStr_7x11(const char *str, mgl_buf_type *struc);
void MGL_PrintStr_12x16(const char *str, mgl_buf_type *struc);
void MGL_PrintStr_17x24(const char *str, mgl_buf_type *struc);
void MGL_PrintStr_23x32(const char *str, mgl_buf_type *struc);
void MGL_PrintStr(const char *str, mgl_buf_type *struc);

// Widgets
void MGL_DrawBar(mgl_bar_gr_type *bar);

// Error
uint16_t MGL_GetErr(void);

#ifdef __cplusplus
extern "C" {
#endif

#endif

/*
 * // Bar graph arguments
 /////////////////////////////////////////////////////////////////
 #define MGL_GRAPH_X 7U
 #define MGL_GRAPH_Y 20U
 #define MGL_GRAPH_WIDTH 146U
 #define MGL_GRAPH_HEIGHT 75U
 #define MGL_GRAPH_BG_COLOR COLOR_BLACK
 #define MGL_GRAPH_STROKE_COLOR COLOR_LIGHT_GRAY
 #define MGL_GRAPH_NUM1_COLOR 0x7BFF
 #define MGL_GRAPH_NUM2_COLOR 0xFBEF
 /////////////////////////////////////////////////////////////////
 */

// #define MGL_DrawHLineW(x,y,w,clr) MGL_FillRect(x,y,x+w-1,y,clr)
// #define MGL_DrawVLineH(x,y,h,clr) MGL_FillRect(x,y,x,y+h-1,clr)
// #define MGL_FillRectWH(x,y,w,h,clr) MGL_FillRect(x,y,x+w-1,y+h-1,clr)
// #define MGL_DrawRectWH(x,y,w,h,clr) MGL_DrawRect(x,y,x+w-1,y+h-1,clr)
// #define MGL_DrawRoundRectWH(x,y,w,h,clr)
// MGL_DrawRoundRect(x,y,x+w-1,y+h-1,clr)