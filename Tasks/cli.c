#include <stdbool.h>
#include "cli.h"
#include "common.h"
#include "logger.h"
#include "cmsis_os.h"
#include "Leds.h"
#include "CliUart.h"

#define RX_COMMANDS_COUNT (4)
#define PARAMS_BUFSIZE (28)
#define DEBUG_ECHO true

typedef struct {
    uint16_t major;
    uint16_t minor;
    uint8_t params[PARAMS_BUFSIZE];
} CLI_Command;

static osMessageQueueId_t rxQueue;
static void CLI_Task(void *argument);

static void Parse(const uint8_t* buffer)
{

}

static void OnCliMessageReady(const uint8_t* const message)
{
    Led_Toggle(BLUE_LED);
    osMessageQueuePut(rxQueue, message, 0, 0);
}

void CLI_Init(void)
{
    osThreadAttr_t taskConfig = {
        .name = "Cli",
        .stack_size = 1024,
        .priority = osPriorityLow
    };
    osThreadId_t cliTaskHandle = osThreadNew(CLI_Task, NULL, &taskConfig);
    (void)cliTaskHandle;

    rxQueue = osMessageQueueNew(RX_COMMANDS_COUNT, CLI_BUFFER_SIZE, NULL);
    CliUart_Init(OnCliMessageReady);
    CliUart_Open();
}

static void CLI_Task(void *argument)
{
    static uint8_t rxBuffer[RX_COMMANDS_COUNT][CLI_BUFFER_SIZE];
    int currentBufferIndex = 0;

    CLI_Init();

    for(;;)
    {
        osStatus_t status = osMessageQueueGet(rxQueue, &rxBuffer[currentBufferIndex], NULL, osWaitForever);
        if (status == osOK)
        {
            if (DEBUG_ECHO)
            {
                LOG_DEBUG("RX: %s", (const char*)rxBuffer[currentBufferIndex]);
            }
            Parse(rxBuffer[currentBufferIndex]);
            increment_modulo(&currentBufferIndex, RX_COMMANDS_COUNT);
        }
    }
}
