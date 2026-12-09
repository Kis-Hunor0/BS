#ifndef _Led_H_
#define _Led_H_

void Led_Init(void);
void Led_Blink();
void Led_Manager();
void Led_Task(void *argument);

#endif
