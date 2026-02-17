#ifndef _LOGGER_H_
#define _LOGGER_H_

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR
} LogLevel;

#define LOG_DEBUG(format, ...) LogMessage(LOG_LEVEL_DEBUG, format, ##__VA_ARGS__)
#define LOG_INFO(format, ...) LogMessage(LOG_LEVEL_INFO, format, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) LogMessage(LOG_LEVEL_WARNING, format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LogMessage(LOG_LEVEL_ERROR, format, ##__VA_ARGS__)

#define MAX_LOG_MESSAGE_LENGTH 120

void LoggerInit(LogLevel level);
void LogMessage(LogLevel level, const char* format, ...);
void SetLogLevel(LogLevel level);
LogLevel GetLogLevel(void);

#endif // _LOGGER_H_
