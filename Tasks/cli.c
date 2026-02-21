#include <stdbool.h>
#include <string.h>
#include "cli.h"
#include "common.h"
#include "logger.h"
#include "cmsis_os.h"
#include "Leds.h"

#define RX_COMMANDS_COUNT (4)
#define PARAMS_BUFSIZE (28)
#define UART_RX_BUFFER_SIZE (64)
#define DEBUG_ECHO true

typedef struct {
    uint16_t major;
    uint16_t minor;
    uint8_t params[PARAMS_BUFSIZE];
} CLI_Command;

static osMessageQueueId_t rxQueue;

static void Parse(const uint8_t* buffer)
{

}

void CLI_GetTaskConfig(osThreadAttr_t* config)
{
    config->name = "Cli";
    config->stack_size = 1024;
    config->priority = osPriorityLow;
}

// TODO Move it to drv
#include "stm32f7xx_hal.h"
extern UART_HandleTypeDef huart3;
static uint8_t rxBuffer[UART_RX_BUFFER_SIZE];
static uint8_t characterIndex = 1;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        if (rxBuffer[characterIndex] == '\r' || characterIndex == UART_RX_BUFFER_SIZE - 1)
        {
            Led_Toggle(BLUE_LED);
            rxBuffer[0] = characterIndex + 1; // Store the length of the command in the first byte
            osMessageQueuePut(rxQueue, &rxBuffer, 0, 0);
            memset(rxBuffer, 0 , UART_RX_BUFFER_SIZE);
            characterIndex = 1;
        }

        HAL_UART_Transmit(&huart3, &rxBuffer[characterIndex], 1, HAL_MAX_DELAY); // Echo back the received character
        characterIndex++;
        // Re-enable interrupt for next byte
        HAL_UART_Receive_IT(&huart3, &rxBuffer[characterIndex], 1);
    }
}
// TODO Move it to drv

static void StartUART_RX(void)
{
    HAL_UART_Receive_IT(&huart3, &rxBuffer[characterIndex], 1);
}

void CLI_Init(void)
{
    rxQueue = osMessageQueueNew(RX_COMMANDS_COUNT, UART_RX_BUFFER_SIZE, NULL);
    StartUART_RX();
}

void CLI_Task(void *argument)
{
    static uint8_t rxBuffer[RX_COMMANDS_COUNT][UART_RX_BUFFER_SIZE];
    int currentBufferIndex = 0;

    CLI_Init();

    for(;;)
    {
        osStatus_t status = osMessageQueueGet(rxQueue, &rxBuffer[currentBufferIndex], NULL, osWaitForever);
        if (status == osOK)
        {
            if (DEBUG_ECHO)
            {
                LOG_DEBUG("RX[%d]: %s\n", rxBuffer[currentBufferIndex][0], (const char*)&rxBuffer[currentBufferIndex][1]);
            }
            Parse(rxBuffer[currentBufferIndex]);
            increment_modulo(&currentBufferIndex, RX_COMMANDS_COUNT);
        }
        osDelay(1000);
    }
}
