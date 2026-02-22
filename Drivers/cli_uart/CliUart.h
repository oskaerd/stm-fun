#ifndef _CLI_UART_H
#define _CLI_UART_H

#define CLI_BUFFER_SIZE (64)

typedef void (*OnMessageReadyCb)(const uint8_t* const message);

void CliUart_Open(void);
void CliUart_Init(OnMessageReadyCb userCb);

#endif // _CLI_UART_H
