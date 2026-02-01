/*
 * dht11.c
 *
 *  Created on: 2026年1月30日
 *      Author: toddw
 */

#include "dht11.h"
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"

/* --------- 微秒延时（DWT） --------- */
static void DWT_Delay_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}


static void DWT_Delay_us(uint32_t us)
{
    uint32_t cycles = us * (SystemCoreClock / 1000000);
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < cycles);
}

/* --------- GPIO 方向控制 --------- */
static void DHT11_Pin_Output(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
}

static void DHT11_Pin_Input(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
}

/* --------- DHT11 启动信号 --------- */
static uint8_t DHT11_Start(void)
{

    DHT11_Pin_Output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);

    taskENTER_CRITICAL();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    DWT_Delay_us(30);

    DHT11_Pin_Input();

    /* 等待 DHT11 拉低（响应信号） */
    DWT_Delay_us(40);
    if (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN))
    {
        taskEXIT_CRITICAL();
        return 0;   // 没有响应
    }

    /* 等待 DHT11 拉高 */
    DWT_Delay_us(80);
    if (!HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN))
    {
        taskEXIT_CRITICAL();
        return 0;   // 响应异常
    }

    taskEXIT_CRITICAL();
    /* 等待响应结束 */
    DWT_Delay_us(80);
    return 1;       // 启动成功
}

/* --------- 读取 1 字节 --------- */
static uint8_t DHT11_ReadByte(void)
{

    uint8_t i, data = 0;
    for (i = 0; i < 8; i++)
    {
        while (!HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN));
        DWT_Delay_us(40);

        if (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN))
        {
            data |= (1 << (7 - i));
            while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN));
        }
    }
    return data;
}

/* --------- 对外接口 --------- */
uint8_t DHT11_Read(uint8_t *temperature, uint8_t *humidity)
{
    uint8_t rh_int, rh_dec, t_int, t_dec, checksum;
    DWT_Delay_Init();

    if (!DHT11_Start())
        return 1;   // 启动失败

    taskENTER_CRITICAL();
    rh_int   = DHT11_ReadByte();
    rh_dec   = DHT11_ReadByte();
    t_int    = DHT11_ReadByte();
    t_dec    = DHT11_ReadByte();
    checksum = DHT11_ReadByte();
    taskEXIT_CRITICAL();

    if (checksum != (rh_int + rh_dec + t_int + t_dec))
        return 2;   // 校验失败

    *humidity    = rh_int;
    *temperature = t_int;

    return 0;       // 成功
}

void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

