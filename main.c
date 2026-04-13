#include "clock_config.h"
#include "lcd.h"
#include "uart.h"
#include <util/delay.h>

static const char ready[] = "QTrai";
static const char ready2[] = "ner";

int main(void)
{
	// PJ0~PJ3 input configuration
	DDRJ &= ~((1<<PJ0)|(1<<PJ1)|(1<<PJ2)|(1<<PJ3));
	PORTJ |= (1<<PJ0)|(1<<PJ1)|(1<<PJ2)|(1<<PJ3);

	// Initialize UART (9600 baud)
	uart_init(115200);

	// Initialize LCD (Peter Fleury library)
	// LCD_DISP_ON = Display ON, Cursor OFF
	lcd_init(LCD_DISP_ON);
	// Display READY message
	lcd_clrscr();
	lcd_gotoxy(0, 0);
	// lcd_puts(ready);
	for(int i = 0; i <5; i++) {
		lcd_putc(ready[i]);
		// lcd_putc('1');
	}

	for(int i = 6; i < 9; i++) {
		lcd_putc(ready2[i - 6]);
		// lcd_putc('1');
	}

	// Send startup message via UART
	uart_puts("System Ready\r\n");
	uart_puts("Monitoring switches: LH, RH, LF, RF\r\n");

	uint8_t prev_state = 0x0F;
	char pushed = 'X';
	char unpushed = '-';

	// LCD update
	lcd_gotoxy(0, 1);	lcd_putc(unpushed);
	lcd_gotoxy(3, 1);	lcd_putc(unpushed);
	lcd_gotoxy(6, 1);	lcd_putc(unpushed);
	lcd_gotoxy(9, 1);	lcd_putc(unpushed);

	lcd_gotoxy(0, 1);
	while (1) {
		uint8_t current_state = PINJ & 0x0F;

		if (current_state != prev_state) {
			// Check state change
			for (uint8_t i = 0; i < 4; i++) {
				if ((prev_state & (1<<i)) != (current_state & (1<<i))) {
					const char names[] = {'1', '2', '3', '4'};

					if (!(current_state & (1<<i))) {
						// Press
						//uart_putc(current_state);
						uart_putc(names[i]);
						// uart_puts(":P\r\n");
					} else {
						// Release
						//uart_putc('D');
						// uart_puts(names[i]);
						// uart_puts(":R\r\n");
					}
				}
			}

			// LCD update
			lcd_gotoxy(0, 1);
			lcd_putc((current_state & (1<<0)) ? unpushed : pushed);
			lcd_gotoxy(3, 1);
			lcd_putc((current_state & (1<<1)) ? unpushed : pushed);
			lcd_gotoxy(6, 1);
			lcd_putc((current_state & (1<<2)) ? unpushed : pushed);
			lcd_gotoxy(9, 1);
			lcd_putc((current_state & (1<<3)) ? unpushed : pushed);

			prev_state = current_state;
		}

		_delay_ms(10);
	}
}
