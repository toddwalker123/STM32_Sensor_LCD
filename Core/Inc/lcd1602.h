/*
 * lcd1602.h
 *
 *  Created on: 2026年1月31日
 *      Author: toddw
 */

#ifndef INC_LCD1602_H_
#define INC_LCD1602_H_

#include "stm32f4xx_hal.h"

/* ===== 引脚定义 ===== */
#define LCD_RS_GPIO_Port GPIOA
#define LCD_RS_Pin       GPIO_PIN_1

#define LCD_E_GPIO_Port  GPIOA
#define LCD_E_Pin        GPIO_PIN_8

#define LCD_D_GPIO_Port GPIOA
#define LCD_D4_Pin       GPIO_PIN_9
#define LCD_D5_Pin       GPIO_PIN_10
#define LCD_D6_Pin       GPIO_PIN_11
#define LCD_D7_Pin       GPIO_PIN_12

/* ===== API ===== */
void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(char *str);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);

#endif /* INC_LCD1602_H_ */
