#include "ssd1306.h"
#include "i2c.h"

//#define SSD1306_ADDR (0x3C << 1)

void SSD1306_Command(uint8_t cmd)
{
    I2C_Start();

    I2C_Address(SSD1306_ADDR);

    I2C_Write(0x00);   // command mode
    I2C_Write(cmd);

    I2C_Stop();
}

void SSD1306_Data(uint8_t *data, uint16_t size)
{
    I2C_Start();

    I2C_Address(SSD1306_ADDR);

    I2C_Write(0x40);   // data mode

    for(uint16_t i=0;i<size;i++)
    {
        I2C_Write(data[i]);
    }

    I2C_Stop();
}

void SSD1306_SetCursor(uint8_t page, uint8_t column)
{
    SSD1306_Command(0xB0 + page);
    SSD1306_Command(column & 0x0F);
    SSD1306_Command(0x10 | (column >> 4));
}

void SSD1306_Clear(void)
{
    for(uint8_t page=0; page<8; page++)
    {
        SSD1306_SetCursor(page,0);

        for(uint8_t i=0;i<128;i++)
        {
            //SSD1306_Data(0x00);
        }
    }
}

void SSD1306_Init(void)
{
    SSD1306_Command(0xAE);
    SSD1306_Command(0x20);
    SSD1306_Command(0x10);
    SSD1306_Command(0xB0);
    SSD1306_Command(0xC8);
    SSD1306_Command(0x00);
    SSD1306_Command(0x10);
    SSD1306_Command(0x40);
    SSD1306_Command(0x81);
    SSD1306_Command(0xFF);
    SSD1306_Command(0xA1);
    SSD1306_Command(0xA6);
    SSD1306_Command(0xA8);
    SSD1306_Command(0x3F);
    SSD1306_Command(0xA4);
    SSD1306_Command(0xD3);
    SSD1306_Command(0x00);
    SSD1306_Command(0xD5);
    SSD1306_Command(0xF0);
    SSD1306_Command(0xD9);
    SSD1306_Command(0x22);
    SSD1306_Command(0xDA);
    SSD1306_Command(0x12);
    SSD1306_Command(0xDB);
    SSD1306_Command(0x20);
    SSD1306_Command(0x8D);
    SSD1306_Command(0x14);
    SSD1306_Command(0xAF);

    SSD1306_Clear();
}

void SSD1306_Test(void)
{
    for(uint8_t page=0; page<8; page++)
    {
        SSD1306_Command(0xB0 + page);
        SSD1306_Command(0x00);
        SSD1306_Command(0x10);

        I2C_Start();
        I2C_Address(SSD1306_ADDR);
        I2C_Write(0x40);

        for(int i=0;i<128;i++)
        {
            I2C_Write(0xFF);
        }

        I2C_Stop();
    }
}
