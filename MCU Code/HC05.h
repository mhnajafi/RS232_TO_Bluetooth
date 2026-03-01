#include <delay.h>
#include <stdio.h>

#ifndef __HC05_H
    #define __HC05_H
#pragma used+

flash char get_name[]={"AT+NAME?\r\n"};
flash char set_name[]={"AT+NAME=ECO\r\n"};
flash char get_pass[]={"AT+PSWD?\r\n"};
flash char set_connection[]={"AT+CMODE=1\r\n"};
flash char set_mode[]={"AT+ROLE=0\r\n"}; 
flash char get_state[]={"AT+STATE?\r\n"};
flash char restore[]={"AT+ORGL\r\n"};
flash char disconnect[]={"AT+DISC\r\n"};

char set_pass[20];
char button_count=0;

#define key PORTE.7
#define led_red PORTA.1
#define led_yellow PORTA.0
#define connected PINE.6
#define button PIND.0
#define DATA_REGISTER_EMPTY (1<<UDRE0)

//================= Header Functions ===========================================
interrupt [TIM0_OVF] void timer0_ovf_isr(void);
interrupt [USART0_RXC] void usart0_rx_isr(void);
interrupt [USART1_RXC] void usart1_rx_isr(void);
void putchar0(char c);
void putchar1(char c);
void at_get_name(void);
void at_set_name(void);
void at_get_pass(void);
void at_set_pass(void);
void at_set_connection(void);
void at_set_mode(void);
void at_get_state(void);
void at_restore(void);
void at_disconnect(void);

//================= Write a character to the USART0 Transmitter ===============
void putchar0(char c)
{
    while ((UCSR0A & DATA_REGISTER_EMPTY)==0);
    UDR0=c;
}

//================= Write a character to the USART1 Transmitter ===============
void putchar1(char c)
{
    while ((UCSR1A & DATA_REGISTER_EMPTY)==0);
    UDR1=c;
}

//================= Timer 0 overflow interrupt service routine =================
interrupt [TIM0_OVF] void timer0_ovf_isr(void)
{
    if(button==0 && connected==1)
    {     
        if(button_count>50)
        {
            while(connected)
            {
                at_disconnect();
            }  
            button_count=0; 
            led_yellow=0;
        }  
        else
        {
            button_count ++;
            led_yellow=button_count&0x04;
        }
    }
    else
    {
        button_count=0;
    }

}

//================= USART0 Receiver interrupt service routine =================
interrupt [USART0_RXC] void usart0_rx_isr(void)
{
    char status,data;
    data=UDR0;      
    if(connected==1) putchar1(data);   
}

//================= USART0 Receiver interrupt service routine =================
interrupt [USART1_RXC] void usart1_rx_isr(void)
{
    char data;
    data=UDR1; 
    if(connected==1) putchar0(data); 
             
}

//================= Read the HC05 Module name =================================
void at_get_name(void)
{
    char i=0;
    key=1;
    delay_ms(100);        
    for(i=0;i<10;i++)
    {
        putchar1(get_name[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}


//================= Change the HC05 Module name =================================
void at_set_name(void)
{
    char i=0;
    key=1;
    delay_ms(100);        
    for(i=0;i<13;i++)
    {
        putchar1(set_name[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;  
}

//================= Read the HC05 Module's password =================================
void at_get_pass(void)
{
    char i=0;
    key=1;
    delay_ms(100);        
    for(i=0;i<10;i++)
    {
        putchar1(get_pass[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}

//================= Set the HC05 Module's password =================================
void at_set_pass(void)
{
    char i=0;
    key=1;
    delay_ms(100); 
    sprintf(set_pass,"AT+PSWD=%cecoiwm97%c\r\n",'"','"');       
    for(i=0;i<20;i++)
    {
        putchar1(set_pass[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}

//================= Set the HC05 Module's Connection =================================
void at_set_connection(void)
{
    char i=0;
    key=1;
    delay_ms(100); 
    for(i=0;i<12;i++)
    {
        putchar1(set_connection[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}

//================= Set the HC05 Module's Mode =================================
void at_set_mode(void)
{
    char i=0;
    key=1;
    delay_ms(100); 
    for(i=0;i<11;i++)
    {
        putchar1(set_mode[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}

//================= Read the HC05 Module's state =================================
void at_get_state(void)
{
    char i=0;
    key=1;
    delay_ms(100);        
    for(i=0;i<11;i++)
    {
        putchar1(get_state[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}

//================= Reset the HC05 Module's to factory settings ==================
void at_restore(void)
{
    char i=0;
    key=1;
    delay_ms(100);        
    for(i=0;i<9;i++)
    {
        putchar1(restore[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}


//================= Disconnect the HC05 Module's from device ==================
void at_disconnect(void)
{
    char i=0;
    key=1;
    delay_ms(100);        
    for(i=0;i<9;i++)
    {
        putchar1(disconnect[i]);
        //delay_us(1);
    }            
    delay_ms(100);
    key=0;       
}
  
#pragma used-
#endif


