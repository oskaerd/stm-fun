#include "logger.h"
#include "stm32f7xx_hal.h"

#define MAX_LOG_ENTRIES 16

typedef struct {
    LogLevel level;
    uint32_t timestamp;
    char message[MAX_LOG_MESSAGE_LENGTH];
} LogEntry;

static struct {
    LogLevel currentLogLevel;
    LogEntry loggerCircularBuffer[MAX_LOG_ENTRIES];
    uint8_t bufferHead;
    uint8_t bufferTail;
} _loggerContext = {
    .currentLogLevel = LOG_LEVEL_DEBUG,
    .loggerCircularBuffer = {},
    .bufferHead = 0,
    .bufferTail = 0
};

extern UART_HandleTypeDef huart3;

void LoggerInit(LogLevel level)
{
    _loggerContext.currentLogLevel = level;
}

void LogMessage(LogLevel level, const char* format, ...)
{

}

void SetLogLevel(LogLevel level)
{
    _loggerContext.currentLogLevel = level;
}

LogLevel GetLogLevel(void)
{
    return _loggerContext.currentLogLevel;
}
