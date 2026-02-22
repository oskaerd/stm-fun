#include <string.h>
#include <stdint.h>
#include "CliUart.h"
#include "stm32f7xx_hal.h"

extern UART_HandleTypeDef huart3;
static uint8_t rxBuffer[CLI_BUFFER_SIZE];
static uint8_t characterIndex = 0;
OnMessageReadyCb messageReadyCallback = NULL;

void CliUart_Init(OnMessageReadyCb userCb)
{
    messageReadyCallback = userCb;
}

void CliUart_Open(void)
{
    HAL_UART_Receive_IT(&huart3, &rxBuffer[characterIndex], 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        if (rxBuffer[characterIndex] == '\n' || characterIndex == CLI_BUFFER_SIZE - 1)
        {
            if (messageReadyCallback != NULL)
            {
                messageReadyCallback(rxBuffer);
            }
            memset(rxBuffer, 0 , CLI_BUFFER_SIZE);
            characterIndex = 0;
        }
        else
        {
            characterIndex++;
        }

        // HAL_UART_Transmit(&huart3, &rxBuffer[characterIndex], 1, HAL_MAX_DELAY); // Echo back the received character
        // Re-enable interrupt for next byte
        HAL_UART_Receive_IT(&huart3, &rxBuffer[characterIndex], 1);
    }
}
