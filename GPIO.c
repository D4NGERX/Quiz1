#include "GPIO.h"

static int pins[2];

inline void GPIO_Init(void)
{
    LED1_TRIS = 0;
    LED2_TRIS = 0;
    SW1_TRIS  = 1;
    SW2_TRIS  = 1;

    LED1_PIN  = 0;
    LED2_PIN  = 0;
}

void gpio_set(int pin, int val)
{
    if (pin < 0 || pin > 1) return;
    pins[pin] = val ? 1 : 0;
}

void gpio_toggle(int pin)
{
    if (pin < 0 || pin > 1) return;
    pins[pin] = !pins[pin];
}

int gpio_get(int pin)
{
    if (pin < 0 || pin > 1) return 0;
    return pins[pin];
}

inline uint8_t SW1_Read(void) { return (SW1_PIN == 0) ? 1 : 0; }
inline uint8_t SW2_Read(void) { return (SW2_PIN == 0) ? 1 : 0; }