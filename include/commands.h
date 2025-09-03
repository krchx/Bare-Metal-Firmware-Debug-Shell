#ifndef COMMANDS_H
#define COMMANDS_H

void cmd_help(void);
void cmd_peek(char *addr_str);
void cmd_poke(char *addr_str, char *val_str);

#endif // COMMANDS_H
