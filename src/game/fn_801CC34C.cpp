#include "port/types.h"
extern "C" {
extern const char lbl_8037B140[];
extern const char lbl_8037B148[];
char* strcpy(char* d, const char* s);   // strcpy
char* strcat(char* d, const char* s);   // strcat
int sprintf(char* d, const char* fmt, ...);   // sprintf
}
// Builds "<name>[suffix]" into buf from the object's name at +0x14 and the optional number v; returns buf.
extern "C" char* Partition__BuildFileName(char* o, char* buf, int v)
{
    strcpy(buf, o + 0x14);
    char tmp[16];
    if (v == 0) sprintf(tmp, lbl_8037B140);
    else sprintf(tmp, lbl_8037B148, v);
    strcat(buf, tmp);
    return buf;
}
