#ifndef _LOGGER_H_
#define _LOGGER_H_

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_LAST = LOG_LEVEL_ERROR
} LogLevel;

#define LOG_DEBUG(format, ...) Logger_LogMessage(LOG_LEVEL_DEBUG, format, ##__VA_ARGS__)
#define LOG_INFO(format, ...) Logger_LogMessage(LOG_LEVEL_INFO, format, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) Logger_LogMessage(LOG_LEVEL_WARNING, format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) Logger_LogMessage(LOG_LEVEL_ERROR, format, ##__VA_ARGS__)

void Logger_Init(LogLevel level);
void Logger_LogMessage(LogLevel level, const char* format, ...);
void SetLogLevel(LogLevel level);
LogLevel GetLogLevel(void);

#endif // _LOGGER_H_
