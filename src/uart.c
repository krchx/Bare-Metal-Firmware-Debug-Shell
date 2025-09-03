#include "uart.h"

// QEMU versatilepb UART0 registers
volatile unsigned int *const UART0DR = (unsigned int *)0x101f1000;
volatile unsigned int *const UART0FR = (unsigned int *)0x101f1018;

void uart_putc(char c)
{
    if (c == '\n')
    {
        while (*UART0FR & (1 << 5))
            ;
        *UART0DR = '\r';
    }
    while (*UART0FR & (1 << 5))
        ;
    *UART0DR = c;
}

void uart_print(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

char uart_getc(void)
{
    while (*UART0FR & (1 << 4))
        ;
    return (char)(*UART0DR);
}
