#include "port/types.h"
extern "C" {
extern char lbl_8037DCF0[], lbl_8037DCF4[];
char* fn_80190CB4(char* d, const char* s);   // strcat
}
// Appends the prefix, the name (+0x1b8) and the suffix to the buffer.
extern "C" void fn_8020B6A0(char* o, char* buf)
{
    fn_80190CB4(buf, lbl_8037DCF0);
    fn_80190CB4(buf, o + 0x1b8);
    fn_80190CB4(buf, lbl_8037DCF4);
}
