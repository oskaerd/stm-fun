#include "CircularBuffer.h"

#define DEBUG_CIRCULAR_BUFFER 0

#if DEBUG_CIRCULAR_BUFFER
#include "stm32f7xx_hal.h"
extern UART_HandleTypeDef huart3;
void DebugPrint(const char* msg)
{
    HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}
#endif

void CircularBuffer_Init(CircularBuffer* cbuf, uint8_t* buffer, uint16_t size)
{

}

void CircularBuffer_Free(CircularBuffer* cbuf)
{

}

bool CircularBuffer_Push(CircularBuffer* cbuf, uint8_t data)
{

}

bool CircularBuffer_Pop(CircularBuffer* cbuf, uint8_t* data)
{

}
