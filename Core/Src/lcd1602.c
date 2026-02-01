/*
 * lcd1602.c
 *
 *  Created on: 2026年1月31日
 *      Author: toddw
 */

#include "lcd1602.h"
#include "cmsis_os.h"


/* ===== 内部函数 ===== */

static void LCD_Delay(uint32_t ms)
{
    volatile uint32_t count;
    while (ms--)
    {
        count = 16000;   // F401 @16MHz 近似
        while (count--) __NOP();
    }
}

void LCD_DelayMs(uint32_t ms)
{
    if (osKernelRunning())
    {
        osDelay(ms);
    }
    else
    {
        HAL_Delay(ms);
    }
}


static void LCD_DelayUs(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    while ((DWT->CYCCNT - start) < ticks);
}


//static void LCD_EnablePulse(void)
//{
//    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_SET);
//    LCD_Delay(1);
//    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
//    LCD_Delay(1);
//}
//static void LCD_EnablePulse(void)
//{
//    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_SET);
//    LCD_DelayUs(10);
//    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
//    LCD_DelayUs(50);
//}

static void LCD_EnablePulse(void)
{
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_SET);
    LCD_DelayUs(1);                  // ≥ 450ns
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
    LCD_DelayUs(1);                  // 给 E 一个完整周期
}


static void LCD_Write4Bits(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_D_GPIO_Port, LCD_D4_Pin, (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D_GPIO_Port, LCD_D5_Pin, (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D_GPIO_Port, LCD_D6_Pin, (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D_GPIO_Port, LCD_D7_Pin, (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    LCD_EnablePulse();
}

/* ===== 对外接口 ===== */

void LCD_SendCommand(uint8_t cmd)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);

    LCD_Write4Bits(cmd >> 4);   // 高 4 位
    LCD_Write4Bits(cmd & 0x0F); // 低 4 位
    // ★ 关键：给 LCD 执行命令的时间
    if (cmd == 0x01 || cmd == 0x02)
        LCD_DelayMs(2);      // 清屏 / 回原点
    else
        LCD_DelayUs(50);     // 其它命令
}

void LCD_SendData(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);

    LCD_Write4Bits(data >> 4);
    LCD_Write4Bits(data & 0x0F);
    LCD_DelayUs(50);   // ≥ 37µs，留余量

}

void LCD_Clear(void)
{
    LCD_SendCommand(0x01);
    LCD_Delay(2);
}


void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    if (row == 0)
        addr = 0x00 + col;
    else
        addr = 0x40 + col;

    LCD_SendCommand(0x80 | addr);
}


void LCD_Print(char *str)
{
    while (*str)
    {
        LCD_SendData(*str++);
    }
}

//void LCD_Init(void)
//{
//    LCD_Delay(40);  // 上电延时
//
//    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
//
//    /* 初始化 4 位模式（固定流程，不能乱） */
//    LCD_Write4Bits(0x03);
//    LCD_Delay(5);
//
//    LCD_Write4Bits(0x03);
//    LCD_Delay(5);
//
//    LCD_Write4Bits(0x03);
//    LCD_Delay(5);
//
//    LCD_Write4Bits(0x02);
//    LCD_Delay(5);
//
//
//    /* 功能设置 */
//    LCD_SendCommand(0x28); // 4位，2行，5x8
//    LCD_SendCommand(0x0C); // 显示开，光标关
//    LCD_SendCommand(0x06); // 自动右移
//    LCD_Clear();
//}

void LCD_Init(void)
{
    LCD_DelayMs(40);   // 上电 >40ms

    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);

    // 强制 8 位模式复位（只写高 4 位）
    LCD_Write4Bits(0x03);
    LCD_DelayMs(5);

    LCD_Write4Bits(0x03);
    LCD_DelayMs(5);

    LCD_Write4Bits(0x03);
    LCD_DelayMs(1);

    // 切换到 4 位模式
    LCD_Write4Bits(0x02);
    LCD_DelayMs(1);

    // 正常指令
    LCD_SendCommand(0x28);
    LCD_SendCommand(0x0C);
    LCD_SendCommand(0x06);
    LCD_Clear();
}


