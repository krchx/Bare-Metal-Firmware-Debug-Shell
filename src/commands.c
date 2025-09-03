#include "uart.h"
#include "util.h"
#include "commands.h"

void cmd_help(void)
{
    uart_print("Bare-Metal Shell v1.0\n");
    uart_print("Commands:\n");
    uart_print("  help         - Show this help\n");
    uart_print("  echo <text>  - Print text back\n");
    uart_print("  peek <addr>  - Read 32-bit value from hex address\n");
    uart_print("  poke <addr> <val> - Write 32-bit hex value to hex address\n");
}

void cmd_peek(char *addr_str)
{
    unsigned int addr = hex_to_int(addr_str);
    unsigned int value = *(unsigned int *)addr;
    char hex_buf[9];
    int_to_hex(value, hex_buf);
    uart_print("Value at 0x");
    uart_print(addr_str);
    uart_print(" is 0x");
    uart_print(hex_buf);
    uart_print("\n");
}

void cmd_poke(char *addr_str, char *val_str)
{
    unsigned int addr = hex_to_int(addr_str);
    unsigned int value = hex_to_int(val_str);
    *(unsigned int *)addr = value;
    uart_print("Wrote 0x");
    uart_print(val_str);
    uart_print(" to 0x");
    uart_print(addr_str);
    uart_print("\n");
}
