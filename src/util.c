#include "util.h"

int str_cmp(const char *s1, const char *s2)
{
    while (*s1 && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

unsigned int hex_to_int(const char *hex_str)
{
    unsigned int val = 0;
    while (*hex_str)
    {
        char byte = *hex_str++;
        if (byte >= '0' && byte <= '9')
            byte = byte - '0';
        else if (byte >= 'a' && byte <= 'f')
            byte = byte - 'a' + 10;
        else if (byte >= 'A' && byte <= 'F')
            byte = byte - 'A' + 10;
        else
            break; // stop on invalid char
        val = (val << 4) | (byte & 0xF);
    }
    return val;
}

void int_to_hex(unsigned int n, char *buf)
{
    const char *hex_chars = "0123456789ABCDEF";
    for (int i = 7; i >= 0; i--)
    {
        buf[i] = hex_chars[n & 0xF];
        n >>= 4;
    }
    buf[8] = '\0';
}
