#include "MGL.h"
#include <string.h>
#include <stdio.h>
#include "MGL_fonts/font_5x8.h"
#include "MGL_fonts/font_7x11.h"
#include "MGL_fonts/font_12x16.h"
#include "MGL_fonts/font_17x24.h"
#include "MGL_fonts/font_23x32.h"


//Display driver
////////////////////////////////////////////////////////////////////////////////////////////
#include "st7735.h"
////////////////////////////////////////////////////////////////////////////////////////////

//Variables
////////////////////////////////////////////////////////////////////////////////////////////
uint16_t MGL_buf_color;
uint16_t MGL_buf_bg_color;
volatile uint8_t MGL_err_var;
////////////////////////////////////////////////////////////////////////////////////////////
/* MGL_err_var:
-0b00000001 - transmit error
-0b00000010 - picture is out of range
-0b00000100 - text is out of range
*/
////////////////////////////////////////////////////////////////////////////////////////////

//Service defines
////////////////////////////////////////////////////////////////////////////////////////////
#define MGL_DISOLVE_COLOR(clr) {*((uint8_t*)&clr+1),*(uint8_t*)&(clr)}
////////////////////////////////////////////////////////////////////////////////////////////

//LOW LEVEL FUNCTIONS (from other library)
//*don't forget to include DC_Cmd function inside SetWindow
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_CS_Select(void){
//	// This should be overridden by the actual display driver
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_CS_Unselect(void){
//	// This should be overridden by the actual display driver
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_DC_Data(void){
//	// This should be overridden by the actual display driver
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_DC_Cmd(void){
//	// This should be overridden by the actual display driver
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_SendCmd(uint8_t cmd){
//	// This should be overridden by the actual display driver
//	(void)cmd;
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_SendData(uint8_t* data_buf, uint8_t data_size){
//	// This should be overridden by the actual display driver
//	(void)data_buf;(void)data_size;
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_SetWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1){
//	    // This should be overridden by the actual display driver
//    (void)x0; (void)y0; (void)x1; (void)y1;
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//__attribute__((weak)) void MGL_DriverInit(void){
//	// This should be overridden by the actual display driver
//}
//////////////////////////////////////////////////////////////////////////////////////////////
//void __attribute__((weak)) MGL_SetOrientation(uint8_t orientation){
//	// This should be overridden by the actual display driver
//	(void)orientation;
//}
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////



//FIGURES
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawPixel(uint8_t x, uint8_t y, uint16_t color){
	uint8_t clr[]=MGL_DISOLVE_COLOR(color);
	
	MGL_CS_Select();
	MGL_SetWindow(x,y,x,y);
	MGL_DC_Data();
	MGL_SendData(clr,sizeof(clr));
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_FillRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color){
	uint8_t clr[]=MGL_DISOLVE_COLOR(color);
	uint16_t FS = (x1 - x0 + 1) * (y1 - y0 + 1);
	
	MGL_CS_Select();
	MGL_SetWindow(x0,y0,x1,y1);
	MGL_DC_Data();
	//for (uint16_t i = 0; i < FS; i++)
	while(FS--)	MGL_SendData(clr,sizeof(clr));
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color) {
#ifdef MGL_USE_CLIPPING
	if(x0>x1 || y0>y1 || x1>MGL_SCR_WIDTH-1 || y1>MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x01;
		return;
	}
#endif
	if (x0 == x1) MGL_DrawVLine(x0,y0,y1,color);
	else if (y0 == y1) MGL_DrawHLine(x0,x1,y0,color);
	else {
			int sx, sy, e2, err;
			int dx = (uint16_t)(x1 - x0);
			int dy = (uint16_t)(y1 - y0);
			sx = (x0 < x1) ? 1 : -1;
			sy = (y0 < y1) ? 1 : -1;
			err = dx - dy;
			for (;;) {
					MGL_DrawPixel(x0, y0, color);
					if (x0 == x1 && y0 == y1) return;
					e2 = err<<1;
					if (e2 > -dy) { 
							err -= dy; 
							x0 += sx; 
					}
					if (e2 < dx) { 
							err += dx; 
							y0 += sy; 
					}
			}
	}
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color){
#ifdef MGL_USE_CLIPPING
	if(x0>x1 || y0>y1 || x1>MGL_SCR_WIDTH-1 || y1>MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x01;
		return;
	}
#endif
  MGL_DrawHLine(x0,y0,x1,color);
  MGL_DrawHLine(x0,y1,x1,color);
  MGL_DrawVLine(x0,y0,y1,color);
  MGL_DrawVLine(x1,y0,y1,color);
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawRoundRect(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color){
#ifdef MGL_USE_CLIPPING
	if(x0>x1 || y0>y1 || x1>MGL_SCR_WIDTH-1 || y1>MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x01;
		return;
	}
#endif
	MGL_DrawVLine(x0, y0+2, y1-2,color);
	MGL_DrawVLine(x1, y0+2, y1-2,color);
	MGL_DrawHLine(x0+2,y0,x1-2,color);
	MGL_DrawHLine(x0+2,y1,x1-2,color);
	MGL_DrawPixel(x0+1,y0+1,color);
	MGL_DrawPixel(x1-1,y0+1,color);
	MGL_DrawPixel(x1-1,y1-1,color);
	MGL_DrawPixel(x0+1,y1-1,color);
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color){
#ifdef MGL_USE_CLIPPING
	if(x-r<0 || y-r<0 || x+r>MGL_SCR_WIDTH-1 || y+r>MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x01;
		return;
	}
#endif
  int _x = 0;
  int _y = r;
  int delta = 1 - 2 * r;
  int error = 0;

  while (_y >= 0){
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
//	int16_t x1 = 0;
//	int16_t y1 = r;
//	
//	MGL_DrawPixel(x, y + r, color);
//	MGL_DrawPixel(x, y - r, color);
//	MGL_DrawPixel(x + r, y, color);
//	MGL_DrawPixel(x - r, y, color);		

//	while (x1 < y1) {
//			if(f >= 0) {
//					y1--;
//					ddF_y += 2;
//					f += ddF_y;
//			}
//			x1++;
//			ddF_x += 2;
//			f += ddF_x;		
//			MGL_DrawPixel(x + x1, y + y1,color);
//			MGL_DrawPixel(x - x1, y + y1,color);
//			MGL_DrawPixel(x + x1, y - y1,color);
//			MGL_DrawPixel(x - x1, y - y1,color);			
//			MGL_DrawPixel(x + y1, y + x1,color);
//			MGL_DrawPixel(x - y1, y + x1,color);
//			MGL_DrawPixel(x + y1, y - x1,color);
//			MGL_DrawPixel(x - y1, y - x1,color);
//	}
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_FillCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color){
#ifdef MGL_USE_CLIPPING
	if(x-r<0 || y-r<0 || x+r>MGL_SCR_WIDTH-1 || y+r>MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x01;
		return;
	}
#endif
	int _x = 0;
  int _y = r;
  int delta = 1 - 2 * r;
  int error = 0;

  while (_y >= 0){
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
//	int16_t x1 = 0;
//	int16_t y1 = r;

//	MGL_DrawHLineW(x-r,y,2*r+1,color);
//	while (x1 < y1) {
//			if(f >= 0) {
//					y1--;
//					ddF_y += 2;
//					f += ddF_y;
//			}
//			x1++;
//			ddF_x += 2;
//			f += ddF_x;
//			MGL_DrawHLineW(x - x1, y + y1, x1*2+1, color);
//			MGL_DrawHLineW(x - x1, y - y1, x1*2+1, color);
//			MGL_DrawHLineW(x - y1, y + x1, y1*2+1, color);
//			MGL_DrawHLineW(x - y1, y - x1, y1*2+1, color);	
//	}					
} 
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_DrawRomb(uint8_t x, uint8_t y, uint8_t r, uint16_t color){
#ifdef MGL_USE_CLIPPING
	if(x-r<0 || y-r<0 || x+r>MGL_SCR_WIDTH-1 || y+r>MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x01;
		return;
	}
#endif
	x+=r;
	y+=r;
	for (uint8_t i=0;i<=r;i++) {
    MGL_DrawPixel(x+i, (y+r)-i, color);
    MGL_DrawPixel(x+i, (y-r)+i, color);
    MGL_DrawPixel(x-i, (y+r)-i, color);
    MGL_DrawPixel(x-i, (y-r)+i, color);
	}
}
//////////////////////////////////////////////////////////////////////////////////////////// 
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


//PICTURE
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief functions draws BMP monochrome
* first 2 elements of array - width and height
* @param[in] *array - ptr of array
* @param[in] x - axis X (from left to right)
* @param[in] y - axis Y (from up to down)
* MGL_SET_TEXT_COLOR(clr) - color of BMP
* MGL_SET_TEXT_BG_COLOR(clr) - background of BMP
*/
void MGL_DrawArray(const uint8_t *array,int8_t x, int8_t y){
	uint16_t array_width = *(array); //arrangle limits
	uint16_t array_height = *(array+1); //arrangle limits
	
#ifdef MGL_USE_CLIPPING
	if(array_width>MGL_SCR_WIDTH-1||array_height>MGL_SCR_HEIGHT-1) return;
	MGL_err_var|=0x02;
#endif
	uint8_t clr[]=MGL_DISOLVE_COLOR(MGL_buf_color);
	uint8_t bg_clr[]=MGL_DISOLVE_COLOR(MGL_buf_bg_color);
	uint8_t raws_amount=array_height/8; // printing chunks amount
	
	MGL_CS_Select();
	for (uint8_t k = 0; k < raws_amount; k++) {
		MGL_SetWindow(x, y + 8 * k, x + array_width - 1, y + 7 + 8 * k);
		MGL_DC_Data();
		for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < array_width; i++) {
				if (*(array+(i+k*array_width)) & 1 << j) {
					MGL_SendData(clr,sizeof(clr));
				} else {
					MGL_SendData(bg_clr,sizeof(bg_clr));
					}
				}
			}
	}
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief functions draws color BMP
* first 2 elements of array - width and height
* function prints area of BMP_BUFF_SIZE
* and than rest (if it left)
* @param[in] *array - ptr of array
* @param[in] x - axis X (from left to right)
* @param[in] y - axis Y (from up to down)
*/
void MGL_DrawColorArray(const uint16_t *array,int8_t x, int8_t y){
	uint16_t array_width = *(array+1); //arrangle limits
	uint16_t array_height = *(array); //arrangle limits
#ifdef MGL_USE_CLIPPING
	if(array_width>MGL_SCR_WIDTH-1||array_height>MGL_SCR_HEIGHT-1) return;
	MGL_err_var|=0x02;
#endif
	uint16_t  pix_buffer[BMP_BUFF_SIZE];   // Pixel buffer (16 bits per pixel)
	uint8_t* clr_buf_ptr=(uint8_t*)&pix_buffer; // color is 16 bit, but we can send only 8 bit array
	uint16_t nb = ((uint16_t)array_height * array_width) / BMP_BUFF_SIZE;// Work out the number whole buffers to send
	
	MGL_CS_Select();
	MGL_SetWindow(x, y, x + array_width - 1, y + array_height - 1);
	MGL_DC_Data();
	// Fill and send "nb" buffers to display
	for (uint8_t i = 0; i < nb; i++) {
		for (uint8_t j = 0; j < BMP_BUFF_SIZE; j++) {
			*(pix_buffer+j) = *(array+(i * BMP_BUFF_SIZE + j+2)); // save in buffer frame chunk
		}
		MGL_SendData(clr_buf_ptr, BMP_BUFF_SIZE*2); // flush it to display
	}
	// Work out number of pixels not yet sent
	uint16_t np = ((uint16_t)array_height * array_width) % BMP_BUFF_SIZE;

	// Send any partial buffer left over
	if (np) {
		for (uint8_t i = 0; i < np; i++) {
			*(pix_buffer+i) = *(array+(nb * BMP_BUFF_SIZE + i+2));
			MGL_SendData(clr_buf_ptr, np);
		}
	}
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////




//TEXT
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintChar_5x8(uint8_t chr,uint8_t x,uint16_t y) {
	if(chr>127) return;
	
	uint8_t clr[]=MGL_DISOLVE_COLOR(MGL_buf_color);
	uint8_t bg_clr[]=MGL_DISOLVE_COLOR(MGL_buf_bg_color);

	MGL_CS_Select();
	MGL_SetWindow(x,y,x+FONT_5x8_WIDTH-1,y+FONT_5x8_HEIGHT-1);
	MGL_DC_Data();
	for (uint8_t j=0;j<FONT_5x8_HEIGHT;j++){
		for (uint8_t i=0;i<FONT_5x8_WIDTH;i++){
			if (*(font_5x8+((chr-32)*FONT_5x8_WIDTH)+i) & 1 << j) {
				MGL_SendData(clr,sizeof(clr));
			} else {
				MGL_SendData(bg_clr,sizeof(bg_clr));
			}
		}
	}
	MGL_CS_Unselect();
	//FillRect(x+FONT_5x8_WIDTH,y,FONT_5x8_SPACING,FONT_5x8_HEIGHT,bg_color); // clrear SPACING between symbols
}
////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintChar_5x8_Resize(uint8_t chr,uint8_t size,uint8_t x,uint16_t y) {	
	if(chr>127) return;
	
	for (uint8_t j=0;j<FONT_5x8_HEIGHT;j++){
		for (uint8_t i=0;i<FONT_5x8_WIDTH;i++){
			if (*(font_5x8+(chr*FONT_5x8_WIDTH)+i) & 1 << j)
				MGL_FillRect(x+size*i,y+size*j,x+size,y+size,MGL_buf_color);
			else MGL_FillRect(x+size*i,y+size*j,x+size,y+size,MGL_buf_bg_color);
		}
	}
}
	//FillRect(x+FONT_5x8_WIDTH*size,y,1*size,(FONT_5x8_HEIGHT)*size,bg_color);// clrear SPACING between symbols
////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintChar_7x11(uint8_t chr,uint16_t x,uint16_t y) {
	uint8_t clr[]=MGL_DISOLVE_COLOR(MGL_buf_color);
	uint8_t bg_clr[]=MGL_DISOLVE_COLOR(MGL_buf_bg_color);
	
	if (chr<32) chr=32;
	if (chr>127) return;
	
	MGL_CS_Select();
	MGL_SetWindow(x,y,x+FONT_7x11_WIDTH-1,y+FONT_7x11_HEIGHT-1);
	MGL_DC_Data();
	for (uint8_t j=0;j<FONT_7x11_HEIGHT;j++){
		for (uint8_t i=0;i<FONT_7x11_WIDTH;i++){
			if (*(font_7x11+(chr-32)*FONT_7x11_HEIGHT+j) & 1 << i) {
				MGL_SendData(clr,sizeof(clr));
			} else {
				MGL_SendData(bg_clr,sizeof(bg_clr));
			}
		}
	}
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintChar_12x16(uint8_t chr,uint8_t x, uint8_t y) {
	uint8_t clr[]=MGL_DISOLVE_COLOR(MGL_buf_color);
	uint8_t bg_clr[]=MGL_DISOLVE_COLOR(MGL_buf_bg_color);
	char char_addr;
	
	if (chr<32) chr=32;
	if (chr>90) char_addr=0;
	else char_addr=*(font_12x16_ptr+(chr-32));
 	
	for (uint8_t k = 0; k < 2; k++) {
	MGL_CS_Select();
		MGL_SetWindow(x, y + 8 * k, x + FONT_12x16_WIDTH - 1, y + 7 + 8 * k);
		MGL_DC_Data();
		for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < FONT_12x16_WIDTH; i++) {
				if (*(font_12x16+(char_addr*FONT_12x16_WIDTH*2 + i+k*FONT_12x16_WIDTH)) & 1 << j) {
				MGL_SendData(clr,sizeof(clr));
			} else {
				MGL_SendData(bg_clr,sizeof(bg_clr));
				}
			}
		}
	}
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintChar_17x24(uint8_t chr,uint8_t x, uint8_t y) {
	uint8_t clr[]=MGL_DISOLVE_COLOR(MGL_buf_color);
	uint8_t bg_clr[]=MGL_DISOLVE_COLOR(MGL_buf_bg_color);
	
	if (chr<32) chr=32;
  char char_pointer;
	if (chr>87) char_pointer=0;
		else char_pointer=*(font_17x24_ptr+(chr-32));
	for (uint8_t k = 0; k < 3; k++) {
	MGL_CS_Select();
		MGL_SetWindow(x, y + 8 * k, x + FONT_17x24_WIDTH - 1, y + 7 + 8 * k);
		MGL_DC_Data();
		for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < FONT_17x24_WIDTH; i++) {
				if (*(font_17x24+(char_pointer * FONT_17x24_WIDTH*3 + i+k*FONT_17x24_WIDTH)) & 1 << j) {
				MGL_SendData(clr,sizeof(clr));
			} else {
				MGL_SendData(bg_clr,sizeof(bg_clr));
				}
			}
		}
	}
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_PrintChar_23x32(uint8_t chr,uint8_t x, uint8_t y) {
	uint8_t clr[]=MGL_DISOLVE_COLOR(MGL_buf_color);
	uint8_t bg_clr[]=MGL_DISOLVE_COLOR(MGL_buf_bg_color);
	
	if (chr<32) chr=32;
  char char_pointer;	
	if (chr>87) char_pointer=0;
		else char_pointer=*(font_23x32_ptr+(chr-32));
	for (uint8_t k = 0; k < 4; k++) {
	MGL_CS_Select();
		MGL_SetWindow(x, y + 8 * k, x + FONT_23x32_WIDTH - 1, y + 7 + 8 * k);
		MGL_DC_Data();
		for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < FONT_23x32_WIDTH; i++) {
				if (*(font_23x32+(char_pointer * FONT_23x32_WIDTH*4 + i+k*FONT_23x32_WIDTH)) & 1 << j) {
				MGL_SendData(clr,sizeof(clr));
			} else {
				MGL_SendData(bg_clr,sizeof(bg_clr));
			}
			}
		}
	}
	MGL_CS_Unselect();
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief print string with 5x8 font
* @param[in] str pointer to printed string
* @param[in] x axis X (from left to right)
* @param[in] y axis Y (from up to down)
*/
void MGL_PrintStr_5x8(char *str,uint8_t x, uint8_t y) {
#ifdef MGL_USE_CLIPPING
	if(y+FONT_5x8_HEIGHT>MGL_SCR_HEIGHT-1){
	MGL_err_var|=0x04;
	return;
}
#endif
	uint8_t shift=FONT_5x8_WIDTH-1+FONT_5x8_SPACING;	//calculate distance to next symbol
	while (*str) {
		MGL_PrintChar_5x8(*str++,x,y); //print next symbol
		x += shift;
#ifdef MGL_USE_CLIPPING
		if (x > MGL_SCR_WIDTH-1-shift) return;	//next symbol X + symbol width > screen resolution -> stop print
#endif
	};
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
void MGL_PrintStr_5x8_Resize(char *str,uint8_t size,uint8_t x, uint8_t y) {
	uint8_t shift=size*(FONT_5x8_WIDTH-1+FONT_5x8_SPACING);	//calculate distance to next symbol
	while (*str) {
		MGL_PrintChar_5x8_Resize(*str++,size,x,y); //print next symbol
		x += shift;
#ifdef MGL_USE_CLIPPING
		//next symbol X + symbol width > screen resolution -> stop print
		if (x > MGL_SCR_WIDTH-1-shift){ 
		MGL_err_var|=0x04;
		return;
	} 
#endif
	};
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief print string with 7x11 font
* @param[in] str pointer to printed string
* @param[in] x axis X (from left to right)
* @param[in] y axis Y (from up to down)
*/
void MGL_PrintStr_7x11(char *str,uint8_t x, uint8_t y) {
#ifdef MGL_USE_CLIPPING
	if(y+FONT_7x11_HEIGHT>MGL_SCR_HEIGHT-1){
	MGL_err_var|=0x04;
	return;
}
#endif
	uint8_t shift=FONT_7x11_WIDTH-1+FONT_7x11_SPACING;	//calculate distance to next symbol
  while (*str) {
    MGL_PrintChar_7x11(*str++,x,y); //print next symbol
		x += shift;
#ifdef MGL_USE_CLIPPING
		//next symbol X + symbol width > screen resolution -> stop print
		if (x > MGL_SCR_WIDTH-1-shift){ 
		MGL_err_var|=0x04;
		return;
	} 
#endif
  };
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief print string with 12x16 font (seven segment)
* @param[in] str pointer to printed string
* @param[in] x axis X (from left to right)
* @param[in] y axis Y (from up to down)
*/
void MGL_PrintStr_12x16(char *str,uint8_t x,uint8_t y) {
#ifdef MGL_USE_CLIPPING
	if(y+FONT_12x16_HEIGHT>MGL_SCR_HEIGHT-1){
	MGL_err_var|=0x04;
	return;
}
#endif
	uint8_t shift=FONT_12x16_WIDTH-1+FONT_12x16_SPACING;	//calculate distance to next symbol
	uint8_t symb_buf;
	
	while (*str) {
		symb_buf=*str++;
		if(symb_buf=='.') x+=FONT_12x16_COMMA_SPACING; //for print float fucntion
		else {
		MGL_PrintChar_12x16(symb_buf,x,y); //print next symbol
		x += shift;
		}
#ifdef MGL_USE_CLIPPING
		//next symbol X + symbol width > screen resolution -> stop print
		if (x > MGL_SCR_WIDTH-1-shift){ 
		MGL_err_var|=0x04;
		return;
	}
#endif
	};
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print string with 17x24 font (seven segment)
	* @param[in] str pointer to printed string
	* @param[in] x axis X (from left to right)
	* @param[in] y axis Y (from up to down)
	*/
void MGL_PrintStr_17x24(char *str,uint8_t x,uint8_t y) {
#ifdef MGL_USE_CLIPPING
	if(y+FONT_17x24_HEIGHT>MGL_SCR_HEIGHT-1){
	MGL_err_var|=0x04;
	return;
}
#endif
	uint8_t shift=FONT_17x24_WIDTH-1+FONT_17x24_SPACING;	//calculate distance to next symbol
	uint8_t symb_buf;
	
	while (*str) {
		symb_buf=*str++;
		if(symb_buf=='.') x+=FONT_17x24_COMMA_SPACING; //for print float fucntion
		else {
		MGL_PrintChar_17x24(symb_buf,x,y); //print next symbol
		x += shift;
		}
#ifdef MGL_USE_CLIPPING
		//next symbol X + symbol width > screen resolution -> stop print
		if (x > MGL_SCR_WIDTH-1-shift){ 
		MGL_err_var|=0x04;
		return;
	} 
#endif
	};
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print string with 23x32 font (seven segment)
	* @param[in] str pointer to printed string
	* @param[in] x axis X (from left to right)
	* @param[in] y axis Y (from up to down)
	*/
void MGL_PrintStr_23x32(char *str,uint8_t x,uint8_t y) {
#ifdef MGL_USE_CLIPPING
	if(y+FONT_23x32_HEIGHT>MGL_SCR_HEIGHT-1){
	MGL_err_var|=0x04;
	return;
}
#endif
	uint8_t shift=FONT_23x32_WIDTH-1+FONT_23x32_SPACING; //calculate distance to next symbol
	uint8_t symb_buf;	
	
	while (*str) {
		symb_buf=*str++;
		if(symb_buf=='.') x+=FONT_23x32_COMMA_SPACING; //for print float fucntion
		else {		
		MGL_PrintChar_23x32(symb_buf,x,y); //print next symbol
		x += shift;
		}
#ifdef MGL_USE_CLIPPING
		//next symbol X + symbol width > screen resolution -> stop print
		if (x > MGL_SCR_WIDTH-1-shift){ 
		MGL_err_var|=0x04;
		return;
	} 
#endif
	};
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print unsigned char to diplay
	* RIGHT ALIGNMENT
	* @param[in] num unsigned char for print
	* @param[in] num_quant quantity of sybols, showed on display (1-3)
	* @param[in] x axis X (from left to right)
	* @param[in] y axis Y (from up to down)
	* @param[in] PrintFuncPtr print string function pointer (to change fonts)
	*/	
void MGL_PrintUcharR(uint8_t num,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t )){
	char uchar_str[5];	//create array for PrintStr, quantity of numbers+"\0"
	//num=245;
		if (num>99) { 
			*uchar_str=num/100;	//uchar_str[0]=2;
			num-=*uchar_str*100;	//num=45;
		} else *uchar_str=' ';	//make space at left side if num<99

		if (num>9) {
			*(uchar_str+1)=num/10;	//uchar_str[1]=4;
			num-=*(uchar_str+1)*10;	//num=5;
		} else *(uchar_str+1)=' ';	//make space at left side if num<9
		
	*(uchar_str+2)=num;	//uchar_str[2]=5;
		
	for (uint8_t i=0;i<3;i++) {
		if (!(*(uchar_str+i)==' ')) *(uchar_str+i)+='0';	//from uchar_str={2,4,5} to {'2','4','5'}
	}
	*(uchar_str+3)='\0'; //add end of string to finish printing in PrintStr function
	(*PrintFuncPtr)(uchar_str,x,y); //flush it to display
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print integer to diplay
	* LEFT ALIGNMENT
	* @param[in] num integer for print
	* @param[in] x axis X (from left to right)
	* @param[in] y axis Y (from up to down)
	* @param[in] PrintFuncPtr print string function pointer (to change fonts)
	*/
void MGL_PrintIntL(int16_t num,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t )){
	//char int_str[6]={0,};
	//MGL_Itoa(num,int_str); //integer to array conversion
	char str[8];	//create array for PrintStr, quantity of numbers+"\0"
	char* str_ptr=str; ///<create ptr to scroll array
	uint16_t div_buf;	//buffer to hold digit for division
	uint16_t div_mask[]={1,10,100,1000,10000}; ///<in order not to use POW function
	uint8_t clear_flag=1; ///<clear zeros flag

  if(num<0){
    num*=-1;
    *str_ptr++='-';
  }

	for(uint8_t i=4;i>0;i--){
			div_buf=(num/div_mask[i]); ///<extract one by one digits from input var
			num-=(div_buf)*div_mask[i]; ///<remove pow in num
			if(div_buf>0) clear_flag=0; ///<wait untill num starts
			if(clear_flag==0) *str_ptr++=div_buf+'0';
	}
	*str_ptr++=num+'0';	///<last digit
	*str_ptr++='\0'; //add end of string to finish printing in PrintStr function
	(*PrintFuncPtr)(str,x,y); //flush it to display by means of PrintStr function
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print integer to diplay
	* RIGHT ALIGNMENT
	* @param[in] num - integer for print
	* @param[in] num_quant - number of digits at screen
	* @param[in] x - axis X (from left to right)
	* @param[in] y - axis Y (from up to down)
	* @param[in] PrintFuncPtr print string function pointer (to change fonts)
	*/
void MGL_PrintUintR(uint16_t num,uint8_t num_quant,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t )) {
	char str[num_quant+2];	//create array for PrintStr, quantity of numbers+"\0"
	char* str_ptr=str; //create ptr to scroll array
	uint16_t div_buf;	//buffer to hold digit for division
	uint16_t div_mask[]={1,10,100,1000,10000}; //in order not to use POW function
	uint8_t clear_flag=1;

	for(uint8_t i=4;i>0;i--){
		if(num_quant>i){ //print only requireble quantitny of digits
			div_buf=(num/div_mask[i]); //extract one by one digits from input var
			num-=(div_buf)*div_mask[i]; //remove pow in num
			if(div_buf>0) clear_flag=0; //wait untill num starts
			if(clear_flag==0) *str_ptr++=div_buf+'0';
				else *str_ptr++=' '; //remove zero before num in string
		}else *str_ptr++=' ';
	}
	*str_ptr++=num+'0';	//last digit
	*str_ptr++='\0'; //add end of string to finish printing in PrintStr function

	(*PrintFuncPtr)(str,x,y); //flush it to display
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print float to display without float usage
	* RIGHT ALIGNMENT
	*	Function uses uint16_t as a num
	* No minus usage
	*	Print comma by yourself,lazy boy
	* num_aft_comma: 2 -> 65535 -> 655.35
	* @param[in] float_num uint16_t (fake float) number (65535 max)
	* @param[in] num_quant_aft_comma quantity of digits after comma
	* @param[in] x axis X (from left to right)
	* @param[in] y axis Y (from up to down)
	* @param[in] PrintFuncPtr chose PrintStr function (Exmpl:FONT_5x8_FP)
	*/	
void MGL_PrintFloatTinyR(uint16_t fake_f,uint8_t num_quant,uint8_t num_aft_comma,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t )) {
	char str[num_quant+2];	//create array for PrintStr, quantity of numbers+"\0"
	char* str_ptr=str; //ptr to scroll array
	uint16_t div_buf;	//buffer to hold digit for division
	uint16_t div_mask[]={1,10,100,1000,10000}; //for not to use POW function
	uint8_t clear_flag=1; //stop clear zeros flag

	for(uint8_t i=num_quant-1,j=0;i>0;i--,j++){
		if(num_quant>i){ //print only requireble quantitny of digits
			div_buf=(fake_f/div_mask[i]); //extract one by one digits from input var
			fake_f-=(div_buf)*div_mask[i]; //remove pow in num
			if(div_buf>0||j>=num_quant-num_aft_comma-1) clear_flag=0; //wait untill num starts(xx12.3)
			if(clear_flag==0) *str_ptr++=div_buf+'0'; //or untill zero before comma (0.12)
				else *str_ptr++=' '; //remove zero before num in string
			if(num_aft_comma==i) *str_ptr++='.';
		}else *str_ptr++=' ';
	}
	*str_ptr++=fake_f+'0';	//last digit
	*str_ptr++='\0'; //add end of string to finish printing in PrintStr function

	(*PrintFuncPtr)(str,x,y); //flush it to your display
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief print float to display without float usage\n
	* LEFT ALIGNMENT
	*	Function uses uint16_t as a num\n
	* No minus usage\n
	*	Print comma by yourself,lazy boy\n
	* num_aft_comma: 2 -> 65535 -> 655.35\n
	* @param[in] float_num uint16_t (fake float) number (65535 max)
	* @param[in] num_quant_aft_comma quantity of digits after comma
	* @param[in] x axis X (from left to right)
	* @param[in] y axis Y (from up to down)
	* @param[in] PrintFuncPtr chose PrintStr function (Exmpl:FONT_5x8_FP)
	*/	
void MGL_PrintFloatTinyL(uint16_t fake_f,uint8_t num_aft_comma,uint8_t x,uint8_t y,void (*PrintFuncPtr)(char *, uint8_t ,uint8_t )) {
	char str[8];	//create array for PrintStr, quantity of numbers+"\0"
	char* str_ptr=str; ///<ptr to scroll array
	uint16_t div_buf;	//buffer to hold digit for division
	uint16_t div_mask[]={1,10,100,1000,10000}; ///<for not to use POW function
	uint8_t clear_flag=1; ///<stop clear zeros flag

	for(uint8_t i=4,j=0;i>0;i--,j++){
			div_buf=(fake_f/div_mask[i]); ///<extract one by one digits from input var
			fake_f-=(div_buf)*div_mask[i]; ///<remove pow in num
			if(div_buf>0) clear_flag=0; ///<wait untill num starts
			if(clear_flag==0) *str_ptr++=div_buf+'0';
      if(num_aft_comma==i && div_buf==0) {
        *str_ptr++='0';
        *str_ptr++='.';
      } else if(num_aft_comma==i) *str_ptr++='.';
	}
	*str_ptr++=fake_f+'0';	///<last digit
	*str_ptr++='\0'; //add end of string to finish printing in PrintStr function

	(*PrintFuncPtr)(str,x,y); //flush it to display
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
/**
	* @brief draw vetrical progress bar\n
	* progress from down to up
	* @param[in] struct bar_gr pointer
	*/	
void MGL_DrawBar(struct bar_gr *t){
#ifdef MGL_USE_CLIPPING
	if(t->num==0){
		MGL_err_var|=0x10;
	}
	if(t->x + t->width > MGL_SCR_WIDTH-1 || t->y +t->length > MGL_SCR_HEIGHT-1) {
		MGL_err_var|=0x08;
		return;
	}
#endif
	uint32_t bar_height;
	if (*t->num > t->num_max) {
		bar_height=t->length-2;
	} else {
		//bar_height= t->num * ((t->length-2) / t->num_max); 
		bar_height=(*t->num*1000) / t->num_max;
		bar_height=(t->length-2)*bar_height;
		bar_height/=1000;
		__NOP();
	}
	MGL_DrawRectWH(t->x,t->y,t->width,t->length,t->stroke_color);
	MGL_FillRectWH(t->x+1,t->y+1,t->width-2,t->length-bar_height-2,t->bg_color);
	MGL_FillRectWH(t->x+1,t->y+1-2+t->length-bar_height,t->width-2,bar_height,t->color);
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
//void MGL_DrawGraph(uint8_t *start_flag,float num1,uint8_t num1_max,float num2,uint8_t num2_max)
//{
//  if ((GRAPH_Y+GRAPH_HEIGHT-1)>MGL_SCR_HEIGHT || (GRAPH_X+GRAPH_WIDTH-1)>MGL_SCR_WIDTH) return;
//	
//  static uint8_t counter;
//	uint8_t strips_quantity5;
//	uint8_t strips_quantity10;
//	
//  if (*start_flag) {
//    *start_flag=0;
//    counter=0;
//    MGL_FillRect_WH(GRAPH_X,GRAPH_Y,GRAPH_WIDTH,GRAPH_HEIGHT,GRAPH_BG_COLOR);
//    MGL_DrawHLine_W(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT,GRAPH_WIDTH,GRAPH_STROKE_COLOR); //y axis
//    MGL_DrawVLine_H(GRAPH_X+6,GRAPH_Y,GRAPH_HEIGHT,GRAPH_STROKE_COLOR); //x axis

//	  if (num1_max>=num2_max) {
//		  strips_quantity5=(uint8_t)(num1_max/5); //4
//		  strips_quantity10=(uint8_t)(num1_max/10); //2
//    } else {
//      strips_quantity5=(uint8_t)(num2_max/5); //4
//      strips_quantity10=(uint8_t)(num2_max/10); //2
//    }
//        
//    for (uint8_t i=1;i<=strips_quantity10;i++) {
//      uint8_t strip_10=(uint8_t)(10*i* ((GRAPH_HEIGHT) / num1_max));
//      MGL_DrawHLine_W(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT-strip_10,6,GRAPH_STROKE_COLOR); //y axis
//    }
//    for (uint8_t j=1;j<=strips_quantity5;j++) {
//      uint8_t strip_5=(uint8_t)(5*j* ((GRAPH_HEIGHT) / num1_max));
//      MGL_DrawHLine_W(GRAPH_X+3,GRAPH_Y+GRAPH_HEIGHT-strip_5,3,GRAPH_STROKE_COLOR); //y axis
//    }


//  }

//	if (counter>(GRAPH_WIDTH-10)) {
//    counter=0;
//	MGL_FillRect_WH(GRAPH_X+7,GRAPH_Y,GRAPH_WIDTH-7,GRAPH_HEIGHT,GRAPH_BG_COLOR);
//    MGL_DrawHLine_W(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT,GRAPH_WIDTH,GRAPH_STROKE_COLOR); //y axis
//	} else counter++;

//	if (num1<0) num1=0;
//	if (num1>num1_max) num1=(float)num1_max;
//	if (num2<0) num2=0;
//	if (num2>num2_max) num2=(float)num2_max;
//	uint8_t num2_length =(num2_max*GRAPH_HEIGHT)/num1_max;
//	uint8_t num1_barMGL_height = (uint8_t)(num1 * ((GRAPH_HEIGHT) / num1_max)); //return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
//	uint8_t num2_barMGL_height = (uint8_t)(num2 * ((num2_length) / num2_max));


//	MGL_DrawPixel(6+1+GRAPH_X+counter,GRAPH_Y+GRAPH_HEIGHT-num1_barMGL_height,GRAPH_NUM1_COLOR);
//	MGL_DrawPixel(6+1+GRAPH_X+counter,GRAPH_Y+GRAPH_HEIGHT-num2_barMGL_height,GRAPH_NUM2_COLOR);
//}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_Itoa(int16_t n, char s[]){
	int16_t i,sign;
	
	if ((sign=n)<0) n=-n;
	i=0;
	do {
		s[i++] = n % 10 + '0';
	} while ((n/=10)>0);
	if (sign<0)	s[i++]='-';
	s[i] = '\0';
	MGL_Reverse(s);
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
void MGL_Reverse(char s[]){
	int16_t i,j;
	char c;
	
	for (i=0,j=strlen(s)-1;i<j;i++,j--) {
		c=s[i];
		s[i]=s[j];
		s[j]=c;
	}
}
////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
//END

