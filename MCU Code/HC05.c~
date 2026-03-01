#include <HC05.h>

#define key PORTE.7
#define DATA_REGISTER_EMPTY (1<<UDRE0)

flash char get_name[]={"AT+NAME?\r\n"};
flash char set_name[]={"AT+NAME?\r\n"};

// Write a character to the USART1 Transmitter

void putcharr0(char c)
{
while ((UCSR0A & DATA_REGISTER_EMPTY)==0);
UDR0=c;
}


void putchar1(char c)
{
while ((UCSR1A & DATA_REGISTER_EMPTY)==0);
UDR1=c;
}


void at_get_name()
{
    char i=0;
    key=1;
    delay_ms(100);
        
    for(i=0;i<10;i++)
    {
        putchar1(get_name[i]);
        //delay_us(10);
    }
    return
}  