#include "UART.h"
#include "constants.h"
#include "avr/io.h"
#include "avr/interrupt.h"

#include "util/delay.h"

void uart_init(struct UART *uart_item){
    UBRR0 = UBRR_val;
    UBRR0H = (uint8_t)(UBRR_val >> 8);
    UBRR0L = (uint8_t)(UBRR_val);
    UCSR0B |= (1 << RXEN0) | (1 << TXEN0);
    UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);
    DDRD |= (1 << 1); // Enable TX
}

void INT_init(struct UART *uart_item){
    UCSR0B |= (1 << RXCIE0);
    sei();
}

void USART_Receive(struct UART *uart_item){
    while ( !(UCSR0A & (1<<RXC0)) )
    ;
    uart_item->char_buffer = UDR0;
}

void USART_Transmit(struct UART *uart_item, unsigned char data ){
    /* Wait for empty transmit buffer */
    while ( !( UCSR0A & (1<<UDRE0)) )
    ;
    /* Put data into buffer, sends the data */
    UDR0 = data;
}

void uart_tx_str(struct UART *uart, char* data){
    unsigned char i = 0;
    while (data[i] != '0' && data[i] != '\0')
    {
        uart->USART_Transmit(uart, data[i]);
        i++;
    } 
    uart->USART_Transmit(uart, data[i]);
}

void USART_Receive_str(struct UART *uart){
    uart->USART_Receive(uart);
    unsigned char i = 0;
    while (uart->char_buffer != '\0')
    {
        uart->str_buf[i] = uart->char_buffer;
        uart->USART_Receive(uart);
        i++;
    }
    uart->str_buf[i] = uart->char_buffer;
}

void USART_Receive_str_len(struct UART *uart){
    uart->USART_Receive(uart);
    unsigned char i = 0;
    for(i; i != 5; i++)
    {
        uart->str_buf[i] = uart->char_buffer;
        uart->USART_Receive(uart);
        i++;
    }
    
}

UART* uart_constructor(){
    UART* uart_item = malloc(sizeof(UART));
    uart_item->str_buf;
    uart_item->char_buffer = 0;
    uart_item->uart_init = uart_init;
    uart_item->INT_init = INT_init;
    uart_item->USART_Receive = USART_Receive;
    uart_item->USART_Transmit = USART_Transmit;
    uart_item->USART_Transmit_str = uart_tx_str;
    uart_item->USART_Receive_str = USART_Receive_str;
    return uart_item;
}
