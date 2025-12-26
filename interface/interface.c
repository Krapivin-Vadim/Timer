#include "constants.h"
#include "avr/io.h"
#include <stdio.h>
#include "avr/interrupt.h"
#include "util/delay.h"
#include "UART.h"
#include <stdlib.h>

UART* UART_ = NULL;
volatile unsigned char pinb_start_state;
volatile unsigned char pinc_start_state;

void IO_init(){
    DDRB &= ~((1 << PB0) | (1 << PB1) | (1 << PB2));
    DDRC &= ~((1 << PC2) | (1 << PC3) | (1 << PC4) | (1 << PC5));
    DDRD |= (1 << PD2) | (1 << PD3);
}

void Interrupt_init(){
    PCICR |= (1 << PCIE0) | (1 << PCIE1);
    PCMSK0 |= (1 << PCINT0) | (1 << PCINT1) | (1 << PCINT2);
    PCMSK1 |= (1 << PCINT10) | (1 << PCINT11) | (1 << PCINT12) | (1 << PCINT13);
    sei();
}


ISR(PCINT0_vect){
    unsigned char current_pinb = PINB;
    unsigned char changed_pins = current_pinb ^ pinb_start_state;
    if ((changed_pins & (1 << PB0)) && (current_pinb & (1 << PB0))){
        UART_->USART_Transmit_str(UART_, "START\n\r\0");
    }
    else if (changed_pins & (1 << PB1) && (current_pinb & (1 << PB1))){
        UART_->USART_Transmit_str(UART_, "PAUSE\n\r\0");
    }
    else if (changed_pins & (1 << PB2) && (current_pinb & (1 << PB2))){
        UART_->USART_Transmit_str(UART_, "RESET\n\r\0");
    }
    
}

ISR(PCINT1_vect){
    unsigned char current_pinb = PINC;
    unsigned char changed_pins = current_pinb ^ pinc_start_state;
    if ((changed_pins & (1 << PC2)) && (current_pinb & (1 << PC2))){
        UART_->USART_Transmit_str(UART_, "INCREASE\n\r\0");
    }
    else if (changed_pins & (1 << PC3) && (current_pinb & (1 << PC3))){
        UART_->USART_Transmit_str(UART_, "LEFT\n\r\0");
    }
    else if (changed_pins & (1 << PC4) && (current_pinb & (1 << PC4))){
        UART_->USART_Transmit_str(UART_, "RIGHT\n\r\0");
    }
    else if (changed_pins & (1 << PC5) && (current_pinb & (1 << PC5))){
        UART_->USART_Transmit_str(UART_, "DECREASE\n\r\0");
    }
}


int main() {
    UART_ = uart_constructor();
    UART_->uart_init(UART_);
    IO_init();
    Interrupt_init();
    unsigned char pinb_start_state = PINB;
    unsigned char pinc_start_state = PINC; 
    while (1) {
        _delay_ms(1000);
    }
    free(UART_);
    return 0;
}
