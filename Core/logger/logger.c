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

void Logger_Init(LogLevel level)
{
    _loggerContext.currentLogLevel = level;
    _loggerContext.lock = osSemaphoreNew(1, 1, NULL);
}

void Logger_LogMessage(LogLevel level, const char* format, ...)
{
    // Skip messages below the current log level
    if (level < _loggerContext.currentLogLevel) {
        return;
    }

    const uint32_t semaphoreTakeTimeout = osWaitForever;
    osSemaphoreAcquire(_loggerContext.lock, semaphoreTakeTimeout);

    // it's temporary just for the lolz
    // need to make separate struct for circlular buffer
    // then also separate trigger like subscription/observer 
    // for serial and cloud objects to do something when message is ready
    // this module should just format message, orchestrate sending and notify subscribers
    // "allocate" message
    _loggerContext.loggerCircularBuffer[_loggerContext.writePtr].level = level;
    // format message
    char* const messageBuffer = _loggerContext.loggerCircularBuffer[_loggerContext.writePtr].message;
    memset(messageBuffer, 0, MAX_LOG_MESSAGE_LENGTH);

    va_list args;
    va_start(args, format);
    vsnprintf(messageBuffer, MAX_LOG_MESSAGE_LENGTH, format, args);
    va_end(args);

    // todo do real timestamp
    _loggerContext.loggerCircularBuffer[_loggerContext.writePtr].timestamp = HAL_GetTick();
    _loggerContext.writePtr = (_loggerContext.writePtr + 1) % MAX_LOG_ENTRIES;

    // this should be some "go" method
    // I think some kind of subscription/observer would be cool. but i want to see sth in the output
    HAL_UART_Transmit(&huart3, (uint8_t*)messageBuffer, strlen(format), HAL_MAX_DELAY);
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
