#ifndef TIMER_H
#define TIMER_H
inline void Timer0_Init(void)
{
    T0CONbits.TMR0ON = 0;   /* stop timer while configuring      */
    T0CONbits.T08BIT = 1;   /* 8-bit mode                        */
    T0CONbits.T0CS   = 0;   /* internal clock (Fosc/4)           */
    T0CONbits.PSA    = 0;   /* prescaler assigned to Timer0      */
    T0CONbits.T0PS   = 0b111; /* 1:256 prescaler                 */

    TMR0 = TIMER0_PRELOAD;  /* preload                           */
    timer0_ovf_count = 0;

    T0CONbits.TMR0ON = 1;   /* start timer                       */
}
inline void Timer0_EnableIntrrupt_Init(void)
{
    INTCONbits.TMR0IE = 1;
    INTCONbits.TMR0IF = 0;
    INTCONbits.GIE    = 1;
    INTCONbits.PEIE   = 1;
}

inline void Timer0_Reset(void)
{
    T0CONbits.TMR0ON  = 0;   /* stop briefly to safely write TMR0 */
    TMR0              = TIMER0_PRELOAD;
    timer0_ovf_count  = 0;
    INTCONbits.TMR0IF = 0;   /* clear any pending flag            */
    T0CONbits.TMR0ON  = 1;   /* restart                           */
}

/* -- Timer0_OverflowHandler ------------------------------------
 *  Call this inside the ISR when TMR0IF is set.
 *  Returns 1 when the full 2-second period has elapsed.
 * ------------------------------------------------------------ */
inline uint8_t Timer0_OverflowHandler(void)
{
    INTCONbits.TMR0IF = 0;         /* clear flag first             */
    TMR0 = TIMER0_PRELOAD;         /* reload for next overflow     */
    timer0_ovf_count++;

    if (timer0_ovf_count >= TIMER0_OVF_TARGET)
    {
        timer0_ovf_count = 0;   /* reset software counter       */
        return 1;                  /* signal: 2 seconds elapsed    */
    }
    return 0;
}

inline void ExternalIntrrupt_Init(void)
{
    INTCONbits.INT0IE = 1;   /* enable INT0                       */
    INTCONbits.INT0IF = 0;   /* clear flag                        */
    INTCON2bits.INTEDG0 = 0; /* falling edge trigger              */
    INTCONbits.GIE    = 1;   /* global interrupt enable           */
}

#endif