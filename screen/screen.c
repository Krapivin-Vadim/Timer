#include "constants.h"
#include "avr/io.h"
#include <stdio.h>
#include "avr/interrupt.h"
#include "util/delay.h"
#include <stdlib.h>
#include "UART.h"
#include "Time.h"
#include "cursor.h"

void ping(){
  PORTB |= (1 << PB7);
  _delay_ms(500);
  PORTB |= (1 << PB7);
}

UART* UART_ = NULL;
Cursor* cursor = NULL;
Time* time = NULL;
unsigned char proccess = 1;

ISR(USART_RX_vect){

    UART_->USART_Receive_str(UART_);
    unsigned char left=1,
                  right = 1,
                  start = 1,
                  pause = 1,
                  reset = 1,
                  increase = 1,
                  decrease = 1;
    unsigned char commands[7][8] = {
        "LEFT",
        "RIGHT",
        "START",
        "PAUSE",
        "RESET",
        "INCREASE",
        "DECREASE"
    };
    uint8_t i = 0;
    while (UART_->str_buf[i] != '\n'){
        if (i < 4){
            if (commands[0][i] != UART_->str_buf[i]){
                left = 0;
            }
        }
        if (i < 5){
            if (commands[1][i] != UART_->str_buf[i]){
                right = 0;
            }
            if (commands[2][i] != UART_->str_buf[i]){
                start = 0;
            }
            if (commands[3][i] != UART_->str_buf[i]){
                pause = 0;
            }
            if (commands[4][i] != UART_->str_buf[i]){
                reset = 0;
            }
        }
        if (commands[5][i] != UART_->str_buf[i]){
                increase = 0;
        }
        if (commands[6][i] != UART_->str_buf[i]){
            decrease = 0;
        }
        i++;
    }
    if(left){
        cursor->move_left(cursor);
    }
    else if(right){
        cursor->move_right(cursor);
    }
    else if(start){
        proccess = 1;
    }
    else if(pause){
        proccess = 0;
    }
    else if(reset){
        time->seconds = 0;
        time->minutes = 0;
        time->hours = 0;
    }
    else if(increase){
        time->add_by_user(time, cursor->cursor);
    }
    else if (decrease){
        time->sub_by_user(time, cursor->cursor);
    }
}



int main() {
    DDRB |= (1 << PB6);
    UART_ = uart_constructor();
    UART_->uart_init(UART_);
    UART_->INT_init(UART_);
    cursor = cursor_constructor();
    time = time_constructor();
    time->init(time);
    time->seconds = 59;
    time->minutes = 59;
    time->hours = 23;
    while (1) {
        time->show(time);
        _delay_ms(500);
        if (proccess){
            time->sub(time);
        }
        
    }
    free(UART_);
    free(time);
    free(cursor);
    return 0;
}
