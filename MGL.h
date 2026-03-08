#ifndef __MGL_H__
#define __MGL_H__


/*////////////////////////////////////////////////////////////////
NOT MINE, BUT MINE GRAPHIC LIB
-library consistc of 5 or more libraries for Adruino, AVR, STM32
-main purpose of the library is low flash usage 

-MGL_PrintIntL - remove old numbers at a screen
-need to check whether adding font into buf (memcpy) better or not
*/////////////////////////////////////////////////////////////////

//Inlcudes
////////////////////////////////////////////////////////
#include "main.h"
#include "color565.h"
#include "st7735_driver/st7735.h"
////////////////////////////////////////////////////////

#ifdef __cplusplus
extern "C" {
#endif

//Redefine low level functions
////////////////////////////////////////////////////////////////////////////////////////////
#define MGL_CS_Select() ST7735_SELECT();
#define MGL_CS_Unselect() ST7735_UNSELECT();
#define MGL_DC_Data() ST7735_DC_DATA();
#define MGL_DC_Cmd() ST7735_DC_CMD();
#define MGL_SendCmd(cmd) ST7735_WriteCommand(cmd);
#define MGL_SendData(data_buf, data_size) ST7735_WriteData(data_buf,data_size);
#define MGL_SetWindow(x0, y0, x1, y1) ST7735_SetAddressWindow(x0, y0, x1, y1);
#define MGL_DriverInit() ST7735_Init();
//#define MGL_SetOrientation(uint8_t orientation);
////////////////////////////////////////////////////////////////////////////////////////////

//Out of display rangle protection
////////////////////////////////
#define MGL_USE_CLIPPING
////////////////////////////////////////////////////////

// Screen resolution
////////////////////////////////////////////////////////
#define MGL_SCR_WIDTH 160
#define MGL_SCR_HEIGHT 128
////////////////////////////////////////////////////////

//BMP buffer size, usage of RAM for function
////////////////////////////////////////////////////////
#define BMP_BUFF_SIZE 64
////////////////////////////////////////////////////////

//Fonts defines
/////////////////////////////////////////////////////////////////
//Function pointers for PrintInt, PrintUchar, PrintFloat 
#define FONT_5x8_FP MGL_PrintStr_5x8
#define FONT_7x11_FP MGL_PrintStr_7x11
#define FONT_12x16_FP MGL_PrintStr_12x16
#define FONT_17x24_FP MGL_PrintStr_17x24
#define FONT_23x32_FP MGL_PrintStr_23x32

#define FONT_5x8_WIDTH 5
#define FONT_5x8_HEIGHT 8
#define FONT_5x8_SPACING 1

#define FONT_7x11_WIDTH 7
#define FONT_7x11_HEIGHT 11
#define FONT_7x11_SPACING 2

#define FONT_12x16_WIDTH 12
#define FONT_12x16_HEIGHT 16
#define FONT_12x16_SPACING 2
#define FONT_12x16_COMMA_SPACING 6

#define FONT_17x24_WIDTH 17
#define FONT_17x24_HEIGHT 24
#define FONT_17x24_SPACING 2
#define FONT_17x24_COMMA_SPACING 6

#define FONT_23x32_WIDTH 23
#define FONT_23x32_HEIGHT 32
#define FONT_23x32_SPACING 3
#define FONT_23x32_COMMA_SPACING 6
/////////////////////////////////////////////////////////////////

//Fast functions
/////////////////////////////////////////////////////////////////
#define MGL_ROUND(x) ((x) >= 0 ? (uint8_t)((x) + 0.5) : (uint8_t)((x)-0.5))
#define MGL_RGB565(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3)) 

#define MGL_SET_BUF_COLOR(clr) MGL_buf_color=(clr)
#define MGL_SET_BUF_BG_COLOR(clr) MGL_buf_bg_color=(clr)
/////////////////////////////////////////////////////////////////

// Bar graph arguments
/////////////////////////////////////////////////////////////////
#define MGL_GRAPH_X 7
#define MGL_GRAPH_Y 20
#define MGL_GRAPH_WIDTH 146
#define MGL_GRAPH_HEIGHT 75	
#define MGL_GRAPH_BG_COLOR COLOR_BLACK
#define MGL_GRAPH_STROKE_COLOR COLOR_LIGHT_GRAY
#define MGL_GRAPH_NUM1_COLOR 0x7BFF
#define MGL_GRAPH_NUM2_COLOR 0xFBEF
/////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////
extern uint16_t MGL_buf_color;
extern uint16_t MGL_buf_bg_color;

struct bar_gr {
	uint16_t *num;
	uint16_t num_max;
	uint8_t x;
	uint8_t y;
	uint8_t width;
	uint8_t length;
	uint16_t color;
	uint16_t bg_color;
	uint16_t stroke_color;
};
/////////////////////////////////////////////////////////////////
extern volatile uint8_t MGL_err_var;
/* MGL_err_var:
-0x01 - figure is out of range
-0x02 - bmp is out of range
-0x04 - text is out of range
-0x08 - widget is out of range
-0x10 - empty pointer in structure
*/
/////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////

//Figures
////////////////////////////////////////////////////////////////////////////////////////////
//#define MGL_DrawPixel(x,y,clr) MGL_FillRect(x,y,x,y,clr);
void MGL_DrawPixel(uint8_t x, uint8_t y, uint16_t color);
void MGL_FillRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);
#define MGL_FillScreen(clr) MGL_FillRect(0,0,MGL_SCR_WIDTH-1,MGL_SCR_HEIGHT-1,(clr))
#define MGL_DrawHLine(x0,y,x1,clr) MGL_FillRect(x0,y,x1,y,clr)
#define MGL_DrawVLine(x,y0,y1,clr) MGL_FillRect(x,y0,x,y1,clr)
void MGL_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);
void MGL_DrawRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);
void MGL_DrawRoundRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);

void MGL_DrawCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color);
void MGL_FillCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color);
void MGL_DrawRomb(uint8_t x, uint8_t y, uint8_t r, uint16_t color);

#define MGL_DrawHLineW(x,y,w,clr) MGL_FillRect(x,y,x+w-1,y,clr)
#define MGL_DrawVLineH(x,y,h,clr) MGL_FillRect(x,y,x,y+h-1,clr)
#define MGL_FillRectWH(x,y,w,h,clr) MGL_FillRect(x,y,x+w-1,y+h-1,clr)
#define MGL_DrawRectWH(x,y,w,h,clr) MGL_DrawRect(x,y,x+w-1,y+h-1,clr)
#define MGL_DrawRoundRectWH(x,y,w,h,clr) MGL_DrawRoundRect(x,y,x+w-1,y+h-1,clr)
////////////////////////////////////////////////////////////////////////////////////////////

//BMP
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawArray(const uint8_t *array,int8_t x, int8_t y);
void MGL_DrawColorArray(const uint16_t *array,int8_t x, int8_t y);
////////////////////////////////////////////////////////////////////////////////////////////

//Text
////////////////////////////////////////////////////////////////////////////////////////////	
void MGL_PrintStr_5x8(char *str,uint8_t x, uint8_t y);
void MGL_PrintStr_5x8_Resize(char *str,uint8_t size,uint8_t x, uint8_t y); //not used in the below functions(int,float...)
void MGL_PrintStr_7x11(char *str,uint8_t x, uint8_t y);
void MGL_PrintStr_12x16(char *str,uint8_t x,uint8_t y);
void MGL_PrintStr_17x24(char *str,uint8_t x,uint8_t y);
void MGL_PrintStr_23x32(char *str,uint8_t x,uint8_t y);

void MGL_PrintUcharR(uint8_t num,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t ));
void MGL_PrintIntL(int16_t num,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t ));
void MGL_PrintUintR(uint16_t num,uint8_t num_quant,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t ));
void MGL_PrintFloatTinyR(uint16_t fake_f,uint8_t num_quant,uint8_t num_aft_comma,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t ));
void MGL_PrintFloatTinyL(uint16_t fake_f,uint8_t num_aft_comma,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t ));
////////////////////////////////////////////////////////////////////////////////////////////

//Vidgets
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawBar(struct bar_gr *t);
////////////////////////////////////////////////////////////////////////////////////////////

//Num to string
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_Itoa(int16_t n, char s[]);
void MGL_Reverse(char s[]);
////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
extern "C" {
#endif

#endif
