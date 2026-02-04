#include <SPI.h>
#include <stdint.h> // Standard integer types

// Define the GPIO numbers
#define LED   8   
#define CS    1    
#define RS    9    
#define RESET 10 
#define MOSI  3   
#define SCK   2    

#define SCREEN_HEIGHT (300)
#define SCREEN_WIDTH  (460)

// Helper: Standard SPI transfer using fixed-width types
void Lcd_Writ_Bus(uint8_t d)
{
    SPI.transfer(d);
}

void Lcd_Write_Com(uint8_t VH)
{
    digitalWrite(RS, LOW); 
    Lcd_Writ_Bus(VH);
}

void Lcd_Write_Data(uint8_t VH)
{
    digitalWrite(RS, HIGH); 
    Lcd_Writ_Bus(VH);
}

void Lcd_Write_Com_Data(uint8_t com, uint8_t dat)
{
    Lcd_Write_Com(com);
    Lcd_Write_Data(dat);
}

// Coordinates must be uint16_t because 320/480 > 255
void Address_set(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    Lcd_Write_Com(0x2a);
    Lcd_Write_Data(x1 >> 8);
    Lcd_Write_Data(x1 & 0xFF);
    Lcd_Write_Data(x2 >> 8);
    Lcd_Write_Data(x2 & 0xFF);
    Lcd_Write_Com(0x2b);
    Lcd_Write_Data(y1 >> 8);
    Lcd_Write_Data(y1 & 0xFF);
    Lcd_Write_Data(y2 >> 8);
    Lcd_Write_Data(y2 & 0xFF);
    Lcd_Write_Com(0x2c);
}

void SPI_Init(void)
{
    SPI.setRX(0);    
    SPI.setCS(CS);   
    SPI.setSCK(SCK); 
    SPI.setTX(MOSI); 

    SPI.begin();
    SPI.beginTransaction(SPISettings(24000000, MSBFIRST, SPI_MODE0));
}

void Lcd_Init(void)
{
    digitalWrite(RESET, HIGH);
    delay(5);
    digitalWrite(RESET, LOW);
    delay(15);
    digitalWrite(RESET, HIGH);
    delay(15);

    digitalWrite(CS, LOW);

    Lcd_Write_Com(0xF0); Lcd_Write_Data(0xC3);
    Lcd_Write_Com(0xF0); Lcd_Write_Data(0x96);
    Lcd_Write_Com(0x36); Lcd_Write_Data(0x68);
    Lcd_Write_Com(0x3A); Lcd_Write_Data(0x05);
    Lcd_Write_Com(0xB0); Lcd_Write_Data(0x80);
    Lcd_Write_Com(0xB6); Lcd_Write_Data(0x00); Lcd_Write_Data(0x02);
    Lcd_Write_Com(0xB5); Lcd_Write_Data(0x02); Lcd_Write_Data(0x03); Lcd_Write_Data(0x00); Lcd_Write_Data(0x04);
    Lcd_Write_Com(0xB1); Lcd_Write_Data(0x80); Lcd_Write_Data(0x10);
    Lcd_Write_Com(0xB4); Lcd_Write_Data(0x00);
    Lcd_Write_Com(0xB7); Lcd_Write_Data(0xC6);
    Lcd_Write_Com(0xC5); Lcd_Write_Data(0x24);
    Lcd_Write_Com(0xE4); Lcd_Write_Data(0x31);
    Lcd_Write_Com(0xE8); Lcd_Write_Data(0x40); Lcd_Write_Data(0x8A); Lcd_Write_Data(0x00); Lcd_Write_Data(0x00); Lcd_Write_Data(0x29); Lcd_Write_Data(0x19); Lcd_Write_Data(0xA5); Lcd_Write_Data(0x33);
    Lcd_Write_Com(0xC2); Lcd_Write_Com(0xA7);

    Lcd_Write_Com(0xE0);
    Lcd_Write_Data(0xF0); Lcd_Write_Data(0x09); Lcd_Write_Data(0x13); Lcd_Write_Data(0x12);
    Lcd_Write_Data(0x12); Lcd_Write_Data(0x2B); Lcd_Write_Data(0x3C); Lcd_Write_Data(0x44);
    Lcd_Write_Data(0x4B); Lcd_Write_Data(0x1B); Lcd_Write_Data(0x18); Lcd_Write_Data(0x17);
    Lcd_Write_Data(0x1D); Lcd_Write_Data(0x21);

    Lcd_Write_Com(0XE1);
    Lcd_Write_Data(0xF0); Lcd_Write_Data(0x09); Lcd_Write_Data(0x13); Lcd_Write_Data(0x0C);
    Lcd_Write_Data(0x0D); Lcd_Write_Data(0x27); Lcd_Write_Data(0x3B); Lcd_Write_Data(0x44);
    Lcd_Write_Data(0x4D); Lcd_Write_Data(0x0B); Lcd_Write_Data(0x17); Lcd_Write_Data(0x17);
    Lcd_Write_Data(0x1D); Lcd_Write_Data(0x21);

    Lcd_Write_Com(0X36); Lcd_Write_Data(0x48);
    Lcd_Write_Com(0xF0); Lcd_Write_Data(0xC3);
    Lcd_Write_Com(0xF0); Lcd_Write_Data(0x69);
    Lcd_Write_Com(0X13);
    Lcd_Write_Com(0X11);
    Lcd_Write_Com(0X29);

    digitalWrite(CS, HIGH);
}

// Fixed: Colors 'c' must be uint16_t for RGB565
void H_line(uint16_t x, uint16_t y, uint16_t l, uint16_t c)
{
    digitalWrite(CS, LOW);
    Address_set(x, y, x + l, y);
    for (uint16_t i = 0; i <= l; i++)
    {
        Lcd_Write_Data(c >> 8);
        Lcd_Write_Data(c & 0xFF);
    }
    digitalWrite(CS, HIGH);
}

void V_line(uint16_t x, uint16_t y, uint16_t l, uint16_t c)
{
    digitalWrite(CS, LOW);
    Address_set(x, y, x, y + l);
    for (uint16_t i = 0; i <= l; i++)
    {
        Lcd_Write_Data(c >> 8);
        Lcd_Write_Data(c & 0xFF);
    }
    digitalWrite(CS, HIGH);
}

void Rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t c)
{
    H_line(x, y, w, c);
    H_line(x, y + h, w, c);
    V_line(x, y, h, c);
    V_line(x + w, y, h, c);
}

void video_print_string(uint8_t * string, font_t *font,
uint8_t x, uint8_t y, uint16_t fg, uint16_t bg)
{

}

void Rectf(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t c)
{
    for (uint16_t i = 0; i < h; i++)
    {
        H_line(x, y + i, w, c);
    }
}

// Convert 8-bit R,G,B to 16-bit RGB565
uint16_t RGB(uint8_t r, uint8_t g, uint8_t b)
{
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

void LCD_Clear(uint16_t j)
{
    digitalWrite(CS, LOW);
    Address_set(0, 0, 319, 479);
    for (uint32_t i = 0; i < (320UL * 480UL); i++)
    {
        Lcd_Write_Data(j >> 8);
        Lcd_Write_Data(j & 0xFF);
    }
    digitalWrite(CS, HIGH);
}

void setup()
{
    pinMode(LED, OUTPUT);
    pinMode(CS, OUTPUT);
    pinMode(RS, OUTPUT);
    pinMode(RESET, OUTPUT);
    pinMode(MOSI, OUTPUT);
    pinMode(SCK, OUTPUT);

    digitalWrite(LED, HIGH);
    digitalWrite(CS, HIGH);
    digitalWrite(RS, HIGH);
    digitalWrite(RESET, HIGH);
    digitalWrite(MOSI, HIGH);
    digitalWrite(SCK, HIGH);

    SPI_Init();
    Lcd_Init();
    LCD_Clear(0x0000); // Black
}

void loop()
{
    for (uint16_t i = 0; i < 500; i++)
    {
        Rect(random(SCREEN_HEIGHT), random(SCREEN_WIDTH), random(20), random(20), (uint16_t)random(65535));
    }
    for (uint16_t i = 0; i < 500; i++)
    {
        Rect(random(SCREEN_HEIGHT), random(SCREEN_WIDTH), random(20), random(20), (uint16_t)0x0);
    }
}