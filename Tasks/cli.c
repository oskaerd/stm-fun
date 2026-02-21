#include <stdbool.h>
#include "cli.h"
#include "common.h"
#include "logger.h"
#include "cmsis_os.h"

#define RX_COMMANDS_COUNT (4)
#define PARAMS_BUFSIZE (27)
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
    bool startsWithOpcode = false;
    if (startsWithOpcode)
    {

    }
    else
    {

    }
}

void CLI_GetTaskConfig(osThreadAttr_t* config)
{
    config->name = "Cli";
    config->stack_size = 1024;
    config->priority = osPriorityLow;
}

void CLI_Init(void)
{
    rxQueue = osMessageQueueNew(RX_COMMANDS_COUNT, sizeof(int), NULL);
}

void CLI_Task(void *argument)
{
    static uint8_t rxBuffer[RX_COMMANDS_COUNT][UART_RX_BUFFER_SIZE];
    uint8_t currentBufferIndex = 0;

    for(;;)
    {
        osStatus_t status = osMessageQueueGet(rxQueue, &rxBuffer[currentBufferIndex], NULL, osWaitForever);
        if (status == osOK) {
            if (DEBUG_ECHO)
            {
                LOG_DEBUG("RX: %s\n", (const char*)rxBuffer[currentBufferIndex]);
            }
            Parse(rxBuffer[currentBufferIndex]);
            increment_modulo(&currentBufferIndex, RX_COMMANDS_COUNT);
        }
    }
}
