#pragma once
#include "constants.h"

typedef struct UART
{
  unsigned char char_buffer;
  char str_buf[LEN_SIZE];
  void (*uart_init)(struct UART *); // "Метод" инициализации UART
  void (*INT_init)(struct UART *);  // "Метод" разрешения прерывания по UART
  void (*USART_Receive)(struct UART *);
  void (*USART_Transmit)(struct UART *, unsigned char data);
  void (*constructor)(struct UART *);
  void (*USART_Transmit_str)(struct UART *, char* data);
  void (*USART_Receive_str)(struct UART *);
} UART;

UART* uart_constructor();