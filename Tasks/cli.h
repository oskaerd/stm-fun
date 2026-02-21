#ifndef _CLI_H_
#define _CLI_H_

#include "cmsis_os.h"

void CLI_GetTaskConfig(osThreadAttr_t* config);
void CLI_Init(void);
void CLI_Task(void *argument);

#endif // _CLI_H_