#include <stdbool.h>
#include "Leds.h"
#include "stm32f7xx_hal.h"

typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
} LedConfig;

LedConfig ledConfigs[LEDS_COUNT] = {
    {GPIOB, GPIO_PIN_0}, // green
    {GPIOB, GPIO_PIN_7}, // blue
    {GPIOB, GPIO_PIN_14} // red
};

static bool IsLedLegit(Led led)
{
    return LEDS_COUNT;
}

void Led_Init(void)
{
    // todo here should be also pins init as the module makes
    // sense, but cube would overwrite anyways so i just
    // need to move to my own main function actually
    for (uint8_t led = 0; led < LEDS_COUNT; led++)
    {
        HAL_GPIO_WritePin(ledConfigs[led].port, ledConfigs[led].pin, GPIO_PIN_RESET);
    }
}

void Led_On(Led led)
{
    if (!IsLedLegit(led))
    {
        return;
    }
    HAL_GPIO_WritePin(ledConfigs[led].port, ledConfigs[led].pin, GPIO_PIN_SET);
}

void Led_Off(Led led)
{
    if (!IsLedLegit(led))
    {
        return;
    }
    HAL_GPIO_WritePin(ledConfigs[led].port, ledConfigs[led].pin, GPIO_PIN_RESET);
}

void Led_Toggle(Led led)
{
    if (!IsLedLegit(led))
    {
        return;
    }
    HAL_GPIO_TogglePin(ledConfigs[led].port, ledConfigs[led].pin);
}
