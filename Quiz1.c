 #include "GPIO.h"
 #include "timers.h"
 
 volatile unsigned char ext_counter = 0;
 volatile unsigned char led1_active = 1;
 
 
void main() {
     Timer0_Init();
     Timer0_EnableIntrrupt_Init();
     ExternalIntrrupt_Init();
     while(1)
     {
             if(SW2_Read())
             {
              Timer0_Reset();
             }
     }
     
     
}

void interrupt()
{
     if(Timer0_OVERFLOW_FLAG && led1_active)
}