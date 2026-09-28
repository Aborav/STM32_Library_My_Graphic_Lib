#ifndef __MGL_H__
#define __MGL_H__

/*
 MY GRAPHIC LIBRARY

 FEATURES:
 -main purpose of the library is low flash usage
 -the library can be connected to different color displays by means of drivers
 -function pointers save flash
 -two implementations of circle functions: one eats 1000 kB
 -in PrintString functions for 12x16/17x24/23x32 pixels print comma by yourself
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
 */

// Includes
////////////////////////////////////////////////////////
#include "color565.h"
#include "main.h"
#include "st7735.h"

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------DEFINES------------------------------------------------*/

// Redefine low level functions
////////////////////////////////////////////////////////
#define MGL_CS_Select() ST7735_SELECT();
#define MGL_CS_Unselect() ST7735_UNSELECT();
#define MGL_DC_Data() ST7735_DC_DATA();
#define MGL_DC_Cmd() ST7735_DC_CMD();
#define MGL_SendCmd(cmd) ST7735_WriteCmd(cmd);
#define MGL_SendData(data_buf, data_size) ST7735_WriteData(data_buf, data_size);
#define MGL_SetWindow(x0, y0, x1, y1) ST7735_SetAddressWindow(x0, y0, x1, y1);
#define MGL_DriverInit() ST7735_Init();
// #define MGL_SetOrientation(uint8_t orientation);

// Screen resolution
////////////////////////////////////////////////////////
#define MGL_SCR_WIDTH 160U
#define MGL_SCR_HEIGHT 128U

// Out of display rangle protection
////////////////////////////////
#define MGL_USE_CLIPPING

// uint16_t
////////////////////////////////////////////////////////
// #define MGL_PRINT_UINT16_L_WITH_NULLS
#define MGL_PRINT_UINT16_L_WITHOUT_NULLS

// fake float
////////////////////////////////////////////////////////
// #define MGL_PRINT_FAKE_F_L_WITH_NULLS
#define MGL_PRINT_FAKE_F_L_WITHOUT_NULLS

// BMP buffer size, usage of RAM for function
////////////////////////////////////////////////////////
#define BMP_BUFF_SIZE 64U

// Fonts defines
////////////////////////////////////////////////////////
// Function pointers for PrintInt, PrintUchar, PrintFloat
#define FONT_5x8_FP MGL_PrintStr_5x8
#define FONT_7x11_FP MGL_PrintStr_7x11
#define FONT_12x16_FP MGL_PrintStr_12x16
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
////////////////////////////////////////////////////////

// Errors
////////////////////////////////////////////////////////
// extern static uint8_t mgl_err_var;

#define MGL_ERR_CLIPP_FIG 0             // figure clipping
#define MGL_ERR_CLIPP_BMP 1             // bit map clipping
#define MGL_ERR_CLIPP_TEXT 2            // text clipping
#define MGL_ERR_CLIPP_WIDG 3            // widget clipping
#define MGL_ERR_EMPTY_PTR 4             // empty structure pointer
#define MGL_ERR_SYMB_QUANT_OOR 5        // symbol quantity is out of range
#define MGL_ERR_FUNC_PTR_NULL 6         // print function pointer = 0
#define MGL_ERR_NOT_ENOUGH_SYMB_QUANT 7 // variable was cut before printing
#define MGL_ERR_NOT_SUPP_SYMB 8         // function doens't support this symbol

/*---------------------------------------------TYPES------------------------------------------------*/

// bar graph structure
////////////////////////////////////////////////////////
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
////////////////////////////////////////////////////////
typedef struct mgl_buf_type mgl_buf_type;
struct mgl_buf_type {
    uint16_t clr;    ///< buffer color
    uint16_t bg_clr; ///< buffer background color
    uint8_t x;       ///< x axis
    uint8_t y;       ///< y axis
    void (*PrintFuncPtr)(
        const char *str,
        mgl_buf_type *r); ///< function pointer for printing (fonts change)
};
extern mgl_buf_type mgl_t;

/*---------------------------------------------STATIC
 * INLINE------------------------------------------------*/
////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
static inline void MGL_SetClr(uint16_t clr, mgl_buf_type *r) {
    if (r)
        r->clr = clr;
}

////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
static inline void MGL_SetBgClr(uint16_t bg_clr, mgl_buf_type *r) {
    if (r)
        r->bg_clr = bg_clr;
}

////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
static inline void MGL_SetCursor(uint8_t x, uint8_t y, mgl_buf_type *r) {
    if (r) {
        r->x = x;
        r->y = y;
    }
}

////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] PrintFuncPtr -> another font print function
 * @Param[out] r -> text parameters structure
 */
static inline void MGL_SetFont(void (*PrintFuncPtr)(const char *,
                                                    mgl_buf_type *),
                               mgl_buf_type *r) {
    if (r && PrintFuncPtr)
        r->PrintFuncPtr = PrintFuncPtr;
}

////////////////////////////////////////////////////////
/**
 * @Brief Function to change text color
 * @Param[in] clr -> color
 * @Param[out] r -> text parameters structure
 */
static inline void MGL_PrintStr(const char *str, mgl_buf_type *r) {
    if (r && r->PrintFuncPtr)
        r->PrintFuncPtr(str, r); // flush it to a display
}

/*---------------------------------------------MACROS------------------------------------------------*/

// change text parameters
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
#define MGL_DRAW_H_LINE(x0, y, x1, clr) MGL_FillRect(x0, y, x1, y, clr)
#define MGL_DRAW_V_LINE(x, y0, y1, clr) MGL_FillRect(x, y0, x, y1, clr)
#define MGL_DRAW_H_Line_W(x, y, w, clr) MGL_FillRect(x, y, x + w - 1, y, clr)
#define MGL_DRAW_V_Line_H(x, y, h, clr) MGL_FillRect(x, y, x, y + h - 1, clr)
#define MGL_FILL_RECT_WH(x, y, w, h, clr)                                      \
    MGL_FillRect(x, y, x + w - 1, y + h - 1, clr)
#define MGL_DRAW_RECT_WH(x, y, w, h, clr)                                      \
    MGL_DrawRect(x, y, x + w - 1, y + h - 1, clr)
#define MGL_DRAW_ROUND_RECT_WH(x, y, w, h, clr)                                \
    MGL_DrawRoundRect(x, y, x + w - 1, y + h - 1, clr)
#define MGL_ROUND(x) ((x) >= 0 ? (uint8_t)((x) + 0.5) : (uint8_t)((x) - 0.5))
#define MGL_RGB565(r, g, b)                                                    \
    (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3))
#define MGL_PRINT_STRING(x) MGL_PrintStr((x), &mgl_t)
/*---------------------------------------------FUNCTIONS------------------------------------------------*/

// Figures
////////////////////////////////////////////////////////////////////////////////////////////
// #define MGL_DrawPixel(x,y,clr) MGL_FillRect(x,y,x,y,clr);
void MGL_DrawPixel(uint8_t x, uint8_t y, uint16_t color);
void MGL_FillRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,
                  uint16_t color);
void MGL_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,
                  uint16_t color);
void MGL_DrawRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,
                  uint16_t color);
void MGL_DrawRoundRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,
                       uint16_t color);
void MGL_DrawCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color);
void MGL_FillCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color);
void MGL_DrawRomb(uint8_t x, uint8_t y, uint8_t r, uint16_t color);

// BMP
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawArray(const uint8_t *array, mgl_buf_type *r);
void MGL_DrawColorArray(const uint16_t *array, const mgl_buf_type *r);
////////////////////////////////////////////////////////////////////////////////////////////

// Text
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintStr_5x8(const char *str, mgl_buf_type *r);
void MGL_PrintStr_5x8_Resize(
    const char *str, uint8_t size,
    mgl_buf_type *r); // not used in the functions below (int,float...)
void MGL_PrintStr_7x11(const char *str, mgl_buf_type *r);
void MGL_PrintStr_12x16(const char *str, mgl_buf_type *r);
void MGL_PrintStr_17x24(const char *str, mgl_buf_type *r);
void MGL_PrintStr_23x32(const char *str, mgl_buf_type *r);

void MGL_PrintUint8_R(uint8_t num, mgl_buf_type *r);
void MGL_PrintInt16_L(int16_t num, uint8_t symb_quant, mgl_buf_type *r);
void MGL_PrintUint16_L(uint16_t num, uint8_t symb_quant, mgl_buf_type *r);
void MGL_PrintInt16_R(int16_t num, uint8_t symb_quant, mgl_buf_type *r);
void MGL_PrintUint16_R(uint16_t num, uint8_t symb_quant, mgl_buf_type *r);
void MGL_PrintFloatTiny_R(uint16_t fake_f, uint8_t symb_quant,
                          uint8_t num_aft_comma, mgl_buf_type *r);
void MGL_PrintFloatTiny_L(uint16_t fake_f, uint8_t symb_quant,
                          uint8_t num_aft_comma, mgl_buf_type *r);

// Widgets
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawBar(mgl_bar_gr_type *t);
////////////////////////////////////////////////////////////////////////////////////////////

// Num to string
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_Itoa(int16_t n, char s[]);
void MGL_Reverse(char s[]);
////////////////////////////////////////////////////////////////////////////////////////////

// Error
////////////////////////////////////////////////////////////////////////////////////////////
/*
 * @brief service function to set error in value
 * @param[in/out] *err_var -> variable to hold errors
 * @param[in] err_code -> error code , shift
 */
static inline void MGL_SetErr(uint16_t *err_var, uint8_t err_code) {
    *err_var |= 1 << err_code;
}
////////////////////////////////////////////////////////////////////////////////////////////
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