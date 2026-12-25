#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int VarInt__ParseDigit(char*, char, int, S32*);   // digit value
// Parse an integer (sign, 0x prefix or the variable's hex default); 0 on bad input.
extern "C" int VarInt__Parse(char* v, const char* str)
{
    if (!str) return 0;
    const char* s = str;
    while (*s == ' ' || *s == '\t') s++;
    if (!*s) return 0;
    int neg = 0;
    if (*s == '-') {
        if (F(int, v, 0x40)) return 0;
        neg = 1;
        s++;
    } else if (*s == '+') {
        s++;
    }
    int hex = F(int, v, 0x44);
    if (*s == '0') {
        char c = *++s;
        if (!c) return 0;
        if (c == 'x' || c == 'X') {
            hex = 1;
            s++;
        }
    }
    int val = 0;
    int base = 10;
    if (hex) base = 16;
    int d;
    while (VarInt__ParseDigit(v, *s, hex, &d)) {
        val = val * base + d;
        s++;
    }
    if (neg) val = -(val & 0x7fffffff);
    return val;
}
