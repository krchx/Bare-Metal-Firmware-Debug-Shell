#include "uart.h"
#include "util.h"
#include "commands.h"

#define CMD_BUFFER_SIZE 128

void shell_run(void)
{
    char cmd_buffer[CMD_BUFFER_SIZE];
    char *tokens[8];

    uart_print("Welcome to the Bare-Metal Debug Shell!\n");
    uart_print("Type 'help' for commands.\n");

    while (1)
    {
        uart_print("> ");
        int i = 0;
        char c;
        while (i < CMD_BUFFER_SIZE - 1)
        {
            c = uart_getc();
            if (c == '\r')
                c = '\n';
            if (c == 0x7F || c == 0x08)
            {
                if (i > 0)
                {
                    i--;
                    uart_putc('\b');
                    uart_putc(' ');
                    uart_putc('\b');
                }
                continue;
            }
            if (c == '\n')
            {
                uart_putc('\n');
                break;
            }
            uart_putc(c);
            cmd_buffer[i++] = c;
        }
        cmd_buffer[i] = '\0';

        int token_count = 0;
        char *next_tok = cmd_buffer;
        while (token_count < 8)
        {
            while (*next_tok == ' ')
                next_tok++;
            if (*next_tok == '\0')
                break;
            tokens[token_count++] = next_tok;
            while (*next_tok && *next_tok != ' ')
                next_tok++;
            if (*next_tok == ' ')
            {
                *next_tok = '\0';
                next_tok++;
            }
        }

        if (token_count > 0)
        {
            char *command = tokens[0];
            if (str_cmp(command, "help") == 0)
                cmd_help();
            else if (str_cmp(command, "echo") == 0)
            {
                if (token_count > 1)
                {
                    uart_print(tokens[1]);
                    uart_print("\n");
                }
            }
            else if (str_cmp(command, "peek") == 0)
            {
                if (token_count > 1)
                    cmd_peek(tokens[1]);
            }
            else if (str_cmp(command, "poke") == 0)
            {
                if (token_count > 2)
                    cmd_poke(tokens[1], tokens[2]);
            }
            else if (str_cmp(command, "quit") == 0)
            {
                uart_print("Exiting shell...\n");
                return;
            }
            else
            {
                uart_print("Unknown command\n");
            }
        }
    }
}
