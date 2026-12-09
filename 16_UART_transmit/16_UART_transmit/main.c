/*
 * 16_UART_transmit.c
 *
 * Created: 10-12-2026 00:13:26
 * Author : bibin
 */ 

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

void uart_init()
{
	//step 1: configure baud rate of 9600
	UBRR0H = 0;
	UBRR0L = 103;
	
	//step 2: enabling UART with transmitter
	UCSR0B |= (1 << TXEN0);
	
	//configuring synchronous mode no parity  bit mode
	UCSR0C |= ((1 << UCSZ01) | (1 << UCSZ02));
}

void sendCharecter(char data)
{
	//waiting until the data register empty
	while(!(UCSR0A & (1 << UDRE0)));
	
	//write the data into the register
	UDR0 = data;
}

void sendString(const char *str)
{
	while( *str != '\0')
	{
		sendCharecter(*str);
		str++;
	}
}


int main(void)
{
	uart_init();
    while (1) 
    {
		sendString("bibin thomas\r\n");
		_delay_ms(1000);
		
    }
}

