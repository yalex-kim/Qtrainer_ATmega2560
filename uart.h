#ifndef UART_H
#define UART_H

#include <avr/io.h>
#include <stdint.h>

// UART initialization
void uart_init(uint32_t baud);

// Send a single character
void uart_putc(char c);

// Send a string
void uart_puts(const char *s);

// Send a string from program memory
void uart_puts_P(const char *s);

// Check if data is available
uint8_t uart_available(void);

// Receive a single character (blocking)
char uart_getc(void);

#endif // UART_H
