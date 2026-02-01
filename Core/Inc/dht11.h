/*
 * dht11.h
 *
 *  Created on: 2026年1月30日
 *      Author: toddw
 */

#ifndef INC_DHT11_H_
#define INC_DHT11_H_

#include "stm32f4xx_hal.h"

#define DHT11_PORT GPIOA
#define DHT11_PIN  GPIO_PIN_7

uint8_t DHT11_Read(uint8_t *temperature, uint8_t *humidity);
void DWT_Init(void);

#endif /* INC_DHT11_H_ */
