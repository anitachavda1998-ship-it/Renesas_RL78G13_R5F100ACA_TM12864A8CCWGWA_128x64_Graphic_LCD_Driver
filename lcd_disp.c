#include "lcd.h"

void LCD_main(void){
	int i; char msg[20];
	LCD_Init();
	LCD_Clear();
	while(1){
	  //LCD_Disp_String("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",3,0,Untitled8x12,8,32);
	 // LCD_Disp_String("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",0,0,font8x5,5);
	  //LCD_Disp_String("Font_9x9",5,1,font9x9,9);
	 //LCD_Disp_String("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",4,1,font7x5,5,32);
	 //LCD_DrawHLine(0, 127, 3, 0xFF); 
	// LCD_DrawHLine(0, 127, 1, 0x01);
	// LCD_DrawHLine(0, 127, 6, 0x01);
	 //LCD_DrawHLine(0, 127, 6, 0xFF);
	 //LCD_DrawVLine(0, 0, 7);
	// LCD_DrawVLine(127, 0, 7);
	 //LCD_DrawHLine(0, 127, 0, 0x01);
	  //LCD_Disp_String("Hello",1,50,font7x5,5);
	// LCD_Disp_String("48.3",3,50,font11x11,11);
	 //LCD_Disp_String("R1 R2 12:00:43 MI.26.12.2025",3,0,Untitled8x12,8);
	  //LCD_Disp_String("0123456789",0,0,Untitled9x15,9,48);
	 //LCD_DrawString_AnyFont("12345",SevenSegNumFont,56,32,0,0);
		//dummyCounter();
		BarGraph_Test();
	 
	}

}