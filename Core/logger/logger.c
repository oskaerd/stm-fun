#include <stdarg.h>
#include <string.h>
#include "stm32f7xx_hal.h"
#include "cmsis_os.h"
#include "logger.h"

#define MAX_LOG_ENTRIES 16
#define MAX_LOG_MESSAGE_LENGTH 120

typedef struct {
    LogLevel level;
    uint32_t timestamp;
    char message[MAX_LOG_MESSAGE_LENGTH];
} LogEntry;

static struct {
    LogLevel currentLogLevel;
    LogEntry loggerCircularBuffer[MAX_LOG_ENTRIES];
    uint8_t readPtr;
    uint8_t writePtr;
    osSemaphoreId_t lock;
} _loggerContext;

extern UART_HandleTypeDef huart3;

void LoggerInit(LogLevel level)
{
    _loggerContext.currentLogLevel = level;
    _loggerContext.lock = osSemaphoreNew(1, 1, NULL);
}

void LogMessage(LogLevel level, const char* format, ...)
{
    // Skip messages below the current log level
    if (level < _loggerContext.currentLogLevel) {
        return;
    }

    const uint32_t semaphoreTakeTimeout = osWaitForever;
    osSemaphoreAcquire(_loggerContext.lock, semaphoreTakeTimeout);

    // "allocate" message
    _loggerContext.loggerCircularBuffer[_loggerContext.writePtr].level = level;
    // todo do real timestamp
    _loggerContext.loggerCircularBuffer[_loggerContext.writePtr].timestamp = HAL_GetTick();
    _loggerContext.writePtr = (_loggerContext.writePtr + 1) % MAX_LOG_ENTRIES;

    // this should be some "go" method
    HAL_UART_Transmit(&huart3, (uint8_t*)format, strlen(format), HAL_MAX_DELAY);
    osSemaphoreRelease(_loggerContext.lock);
}

void SetLogLevel(LogLevel level)
{
    _loggerContext.currentLogLevel = level;
}

LogLevel GetLogLevel(void)
{
    return _loggerContext.currentLogLevel;
}
