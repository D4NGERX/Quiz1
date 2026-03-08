#ifndef GPIO_H
#define GPIO_H

#define LED1_TRIS     TRISBbits.TRISB0
#define LED1_PIN      LATBbits.LATB0

#define LED2_TRIS     TRISBbits.TRISB1
#define LED2_PIN      LATBbits.LATB1

#define SW1_TRIS      TRISAbits.TRISA0
#define SW1_PIN       PORTAbits.RA0

#define SW2_TRIS      TRISAbits.TRISA1
#define SW2_PIN       PORTAbits.RA1

void gpio_init(void);
void gpio_set(int pin, int val);
void gpio_toggle(int pin);
int  gpio_get(int pin);
uint8_t SW1_Read(void);
uint8_t SW2_Read(void);

#endif