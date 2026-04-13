#include "uart.h"
#include "Config/clock_config.h"
#include <avr/io.h>
#include <avr/pgmspace.h>

// Initialize UART0 with specified baud rate
void uart_init(uint32_t baud)
{
    uint16_t ubrr = F_CPU / 16 / baud - 1;

    // Set baud rate
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    // Enable receiver and transmitter
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // Set frame format: 8 data bits, 1 stop bit, no parity
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

// Send a single character
void uart_putc(char c)
{
    // Wait for empty transmit buffer
    while (!(UCSR0A & (1 << UDRE0)));

    // Put data into buffer, sends the data
    UDR0 = c;
}

// Send a string from SRAM
void uart_puts(const char *s)
{
    while (*s) {
        uart_putc(*s++);
    }
}

// Send a string from program memory (Flash)
void uart_puts_P(const char *s)
{
    char c;
    while ((c = pgm_read_byte(s++))) {
        uart_putc(c);
    }
}

// Check if data is available to read
uint8_t uart_available(void)
{
    return (UCSR0A & (1 << RXC0));
}

// Receive a single character (blocking)
char uart_getc(void)
{
    // Wait for data to be received
    while (!(UCSR0A & (1 << RXC0)));

    // Get and return received data from buffer
    return UDR0;
}
