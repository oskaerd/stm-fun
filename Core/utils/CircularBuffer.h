#ifndef _CIRCULAR_BUFFER_H_
#define _CIRCULAR_BUFFER_H_

#include <stdint.h>

typedef struct {
    uint8_t* buffer;
    uint16_t readPtr;
    uint16_t writePtr;
    uint16_t max;
} CircularBuffer;

void CircularBuffer_Init(CircularBuffer* cbuf, uint8_t* buffer, uint16_t size);
void CircularBuffer_Free(CircularBuffer* cbuf);
bool CircularBuffer_Write(CircularBuffer* cbuf, uint8_t data);
bool CircularBuffer_Read(CircularBuffer* cbuf, uint8_t* data);

#endif // _CIRCULAR_BUFFER_H_