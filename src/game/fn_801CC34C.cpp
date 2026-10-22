#include "port/types.h"
extern "C" {
extern const char lbl_8037B140[];
extern const char lbl_8037B148[];
char* fn_80190DEC(char* d, const char* s);   // strcpy
char* fn_80190CB4(char* d, const char* s);   // strcat
int fn_8018E650(char* d, const char* fmt, ...);   // sprintf
}
// Builds "<name>[suffix]" into buf from the object's name at +0x14 and the optional number v; returns buf.
extern "C" char* fn_801CC34C(char* o, char* buf, int v)
{
    fn_80190DEC(buf, o + 0x14);
    char tmp[16];
    if (v == 0) fn_8018E650(tmp, lbl_8037B140);
    else fn_8018E650(tmp, lbl_8037B148, v);
    fn_80190CB4(buf, tmp);
    return buf;
}
