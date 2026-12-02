#pragma sfr

// LCD DATA PINS
#define DB0 P1.0
#define DB1 P1.1
#define DB2 P1.2
#define DB3 P1.3
#define DB4 P1.4
#define DB5 P1.5
#define DB6 P1.6
#define DB7 P1.7

// LCD CONTROL PINS
#define CS P2.0
#define RST P2.1
#define A0 P2.2
#define WR P2.3
#define RD P14.7

//LCD COMMANDS
#define DISP_ON    0xAF
#define DISP_OFF   0xAE
#define COM_OSD    0xC8
#define NO_OP        0xF0
#define PAGE_SET   0xB0
#define COLUMN_HSET  0x11
#define COLUMN_LSET  0x00
#define  RESET_CMD      0xE2 
#define ADC_SELECT 0xA0
#define DISP_NORMAL 0xA6
#define DISP_PIXEL_NORMAL  0xA4
#define LCD_BIAS  0xA2
#define POWER_CONTROL 0x2F // All power circuit On
#define VOL_RIR  0x27
#define ELECTRONIC_1VOL 0x81
#define ELECTRONIC_2VOL 0x82
#define SLEEP_ON 0xAC // Enter sleep mode
#define SLEEP_OFF 0xAD //Exit sleep mode
#define START_LINE 0x40
#define BOOST_1RATIO 0xF8 // Booster ratio set
#define BOOST_2RATIO 0x04 // 6x booster

/*LCD*/
#define PAGE1	0xB0
#define PAGE2	0xB1
#define PAGE3	0xB2
#define PAGE4	0xB3
#define PAGE5	0xB4
#define PAGE6	0xB5
#define PAGE7	0xB6
#define PAGE8	0xB7

#define COL1	1
#define COL2	2
#define COL3	3
#define COL4	4
#define COL5	5
#define COL6	6
#define COL7	7
#define COL8	8
#define COL9	9
#define COL10	10
#define COL11	11
#define COL12	12
#define COL13	13
#define COL14	14
#define COL15	15
#define COL16	16
#define COL17	17
#define COL18	18
#define COL19	19
#define COL20	20
#define COL21	21

extern const char font7x5[];
extern const char font9x9[];
extern const char font11x11[];
extern const char Untitled8x12[];
extern const char font8x5[];
extern const char SevenSegNumFont[];
extern const char SevenSegNumFont_Page[];
extern const char Untitled9x15[];

void delay(void);
void delay1(int t);
void dummyCounter(void);
void LCD_Clear_region(int SP, int SC, int EP, int EC);
void LCD_RESET(void);
void LCD_write_CMD(unsigned char data);
void LCD_write_data(unsigned char data);
void Set_Address(int page, int col);
void LCD_Char_Disp(char c,int page, int col, const char *font,int width,int index);
void LCD_Disp_String(const char *str , int page, int col, const char *font,int width,int index);
void LCD_Init(void);
void LCD_Clear(void);
int Font_GetOffset(char c, const char *font,int width,int index);
void LCD_DrawHLine(int x1, int x2, int page, unsigned char mask);
void LCD_DrawVLine(int x, int y1, int y2);
void LCD_DrawString_AnyFont(const char *str, const char *font,int height, int width,int page,int col);
void LCD_DrawChar_AnyFont(char ch,const char *font,int startCol, int startPage,int height,int width);
void BarGraph_Test(void);
void LCD_DrawBarGraph(int percent,int page,int SC,int EC);
