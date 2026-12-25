#include "port/types.h"
extern "C" {
extern char lbl_8037DCF0[], lbl_8037DCF4[];
char* strcat(char* d, const char* s);   // strcat
}
// Appends the prefix, the name (+0x1b8) and the suffix to the buffer.
extern "C" void fn_8020B6A0(char* o, char* buf)
{
    strcat(buf, lbl_8037DCF0);
    strcat(buf, o + 0x1b8);
    strcat(buf, lbl_8037DCF4);
}
