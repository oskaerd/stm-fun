#ifndef _LEDS_H_
#define _LEDS_H_

typedef enum {
    GREEN_LED,
    BLUE_LED,
    RED_LED,
    LEDS_COUNT
} Led;

void Led_Init(void);
void Led_On(Led led);
void Led_Off(Led led);
void Led_Toggle(Led led);

#endif // _LED_H_
