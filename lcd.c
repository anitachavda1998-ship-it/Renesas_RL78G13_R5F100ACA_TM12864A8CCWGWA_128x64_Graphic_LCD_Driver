#include "lcd.h"

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//LCD RESET
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void LCD_RESET(void){
	RST = 0;
	delay1(100);
	RST = 1;
	delay1(100);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//SEND COMMAND TO LCD
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void LCD_write_CMD(unsigned char data){
	A0 = 0;
	CS = 0;
	RD = 1;
	WR = 0;
	
	if((data&0x01)==0x01)	DB0 = 1;
	else	DB0 = 0; 
	
	if((data&0x02)==0x02)	DB1 = 1;
	else	DB1 = 0; 
	
	if((data&0x04)==0x04)	DB2 = 1;
	else	DB2 = 0; 
	
	if((data&0x08)==0x08)	DB3 = 1;
	else	DB3 = 0; 
	
	if((data&0x10)==0x10)	DB4 = 1;
	else	DB4 = 0; 
	
	if((data&0x20)==0x20)	DB5 = 1;
	else	DB5 = 0; 
	
	if((data&0x40)==0x40)	DB6 = 1;
	else	DB6 = 0; 
	
	if((data&0x80)==0x80)	DB7 = 1;
	else	DB7 = 0; 
	
	WR = 1;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//WRITE DATA TO LCD
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void LCD_write_data(unsigned char data){
	A0 = 1;
	CS = 0;
	RD = 1;
	WR = 0;
	
	if((data&0x01)==0x01)	DB0 = 1;
	else	DB0 = 0; 
	
	if((data&0x02)==0x02)	DB1 = 1;
	else	DB1 = 0; 
	
	if((data&0x04)==0x04)	DB2 = 1;
	else	DB2 = 0; 
	
	if((data&0x08)==0x08)	DB3 = 1;
	else	DB3 = 0; 
	
	if((data&0x10)==0x10)	DB4 = 1;
	else	DB4 = 0; 
	
	if((data&0x20)==0x20)	DB5 = 1;
	else	DB5 = 0; 
	
	if((data&0x40)==0x40)	DB6 = 1;
	else	DB6 = 0; 
	
	if((data&0x80)==0x80)	DB7 = 1;
	else	DB7 = 0;
	
	WR = 1;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// SET PAGE AND COLUMN ADDRESS
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void Set_Address(int page, int col){ 
	LCD_write_CMD(0xB0 | (page & 0x0F)); // page 0-7
	LCD_write_CMD(0x10 | ((col >> 4) & 0x0F)); // column higher nibble
	LCD_write_CMD(0x00 | (col & 0x0F)); // column lower nibble
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//DISPLAY THE CHARACTER
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void LCD_Char_Disp(char c,int page, int col, const char *font,int width,int index){
	int i,offset,width1,data;
	
	if (c < 32 || c > 127) return;	
	
	if ( width < 8){
		Set_Address(page,col);
		offset = (c - index)*width;
		for(i = 0; i < width; i++){
			LCD_write_data(font[offset + i]);
		}
	}else{
	  Set_Address(page,col);
	  offset = (c - index )*(width *2 + 1);
	  width1 = font[offset];
	  offset++;
	  for(i = 0; i < width1; i++){
	  	LCD_write_data(font[offset + i*2]);
	  }
	  Set_Address(page + 1,col);
	  for(i = 0; i < width1; i++){
	  	LCD_write_data(font[offset + i*2 + 1]);
	  }
	}
	
}

void LCD_Disp_String(const char *str , int page, int col, const char *font,int width,int index){
    int offset,width1;
	if(width < 8){
		while(*str){
			if(col+width > 128){
				col = 0;
				page++;
				if(page > 8)break;
			}
			LCD_Char_Disp(*str,page,col,font,width,index);
			col += width + 1;
			str++;	
		}
	} else {
		while(*str){
			offset = Font_GetOffset(*str, font,width,index);
			width1 = font[offset];
			if(col + width1 > 128){
				col = 0;
				page += 2;
				if(page > 8)break;
			}
			LCD_Char_Disp(*str,page,col,font,width,index);
			col += width1 + 1;
			str++;	
		}
	}	

}
// Pass 32 for full character array(32 - 127) and pass 48 for digits only(0-9)
int Font_GetOffset(char c, const char *font,int width,int index)
{
    int i, offset = 0;
    if (c < 32 || c > 127) return -1;

    offset = (c - index )*(width *2 + 1);
    return offset;
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//CLEAR THE LCD SCREEN
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

void LCD_Clear(void){
  unsigned char i=0, j=0;
  Set_Address(PAGE1,COL1); // Set initial page and column address
  
  for(i=0; i<8;i++){
    for(j=0; j<128; j++){
       LCD_write_data(0x00);
    }
    Set_Address(PAGE1 + i + 1 , COL1); // Increment page address
  }
  Set_Address(PAGE1,COL1); // Set initial page and column address
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//CLEAR THE SPECIFIC REGION OF LCD SCREEN
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

void LCD_Clear_region(int SP, int SC, int EP, int EC){
	
	int page,col;
	if(SP < 0) SP = 0;
        if(EP > 7)   EP = 7;
        if(SC < 0)  SC = 0;
        if(EC > 127)  EC = 127;
	
	for(page = SP; page <= EP; page++){
		Set_Address(page,SC);
		for(col = SC; col <= EC; col++){
			LCD_write_data(0x00);
		}
	}
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//LCD INITILIZATION
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void LCD_Init(void){
	LCD_RESET();
	
	LCD_write_CMD(ADC_SELECT); // Normal (Left to right)
	LCD_write_CMD(COM_OSD); // Normal (Top to bottom)
	LCD_write_CMD(LCD_BIAS); // LCD bais 1/9
	LCD_write_CMD(START_LINE); // Start line of Display
	LCD_write_CMD(POWER_CONTROL); // All inetrnal power circuit on
	
	//Booster ratio set
	LCD_write_CMD(BOOST_1RATIO);
	LCD_write_CMD(BOOST_2RATIO);
	
	LCD_write_CMD(VOL_RIR); //Internal resistor ratio
	// Electronic Volume (fine contrast)
	LCD_write_CMD(ELECTRONIC_1VOL);
	LCD_write_CMD(ELECTRONIC_2VOL);
	
	LCD_write_CMD(DISP_ON);
	
	
}
//==============================================
// DELAY FUNCTION
//==============================================
void delay1(int t)
{
	unsigned int i,j;	
       for(i=0;i<t;i++){
	       for(j = 0; j < 1200; j++);
       }

}

//==============================================
// Draw horizontal line
//==============================================

void LCD_DrawHLine(int x1, int x2, int page, unsigned char mask)
{
    int x;
    if (page < 0 || page > 7) return;
    if (x1 < 0) x1 = 0;
    if (x2 > 127) x2 = 127;

    Set_Address(page, x1);
    for (x = x1; x <= x2; x++)
    {
        LCD_write_data(mask);
    }
}

//==============================================
//Draw vertical Line
//==============================================

void LCD_DrawVLine(int x, int y1, int y2)
{
    int page,startPage,endPage;
    unsigned char startMask, endMask;

    if (x < 0 || x > 127) return;
    if (y1 > y2) return;


    for (page = y1; page <= y2; page++)
    {
        Set_Address(page, x);

	LCD_write_data(0xFF);
	
    }
}

//==============================================
// DUMMY COUNTER FOR COUNT DOWN FROM 9999 TO 0
//==============================================

void dummyCounter(void){
	int i;
	char str[20];
	
	for(i = 9999; i >=0 ; i--){
		sprintf(str,"%d",i);
		//LCD_Disp_String(str,3,50,Untitled9x15,9);
		LCD_DrawString_AnyFont(str,SevenSegNumFont,56,32,0,0);
		delay1(2000);
		LCD_Clear_region(3,50,4,86);
		//LCD_Clear_region(4,0,5,127);
	}
}

//==============================================
// SEVEN SEGMENT DIDGIS 0 TO 9
//==============================================
void LCD_DrawChar_AnyFont(char ch,const char *font,int startCol, int startPage,int height,int width)
{
    int page,index,x,y,data;
    page = (height + 7)/8;
    index = ch * width *page;
    
    for(x = 0; x < page; x++){
	 Set_Address(startPage + x,startCol);
	 for(y = 0; y < width; y++){
	 	data = font[index + x*width + y];
		LCD_write_data(data);		
	 }
    }

}

void LCD_DrawString_AnyFont(const char *str, const char *font,int height, int width,int page,int col)
{  
	char ch;

    while (*str)
    {   
	    ch = *str - '0';
        LCD_DrawChar_AnyFont(ch,font,col,page,height,width);

        col += (width + 1);   // move cursor dynamically
        str++;
    }
}


//==============================================
// BARGRAPH 0 TO 100%
//==============================================
void BarGraph_Test(void)
{
    int i;

    for(i = 0; i <= 100; i++)
    {
        LCD_DrawBarGraph(i,7,1,127);
        delay1(100);
    }
}

void LCD_DrawBarGraph(int percent,int page,int SC,int EC)
{
    int barWidth,totalWidth;
    int col;

    if(percent > 100) percent = 100;

    // total bar width in pixels
     totalWidth = EC - SC;

    // calculate filled width
    barWidth = (percent * totalWidth) / 100;

    // draw filled part
    Set_Address(page, SC);
    for(col = 0; col < barWidth; col++)
    {
        LCD_write_data(0xFF);   // full 8-pixel height
    }

    // clear remaining part
    for(col = barWidth; col < totalWidth; col++)
    {
        LCD_write_data(0x00);
    } 

}



