#ifndef UTIL_H
#define UTIL_H

unsigned int hex_to_int(const char *hex_str);
void int_to_hex(unsigned int n, char *buf);
int str_cmp(const char *s1, const char *s2);

#endif // UTIL_H
