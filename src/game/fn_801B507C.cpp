#include "port/types.h"
extern "C" { char* fn_80190CB4(char*, const char*); void fn_801CE860(void*, char*); }
extern "C" int fn_801B507C(GP(void)* s, const char* name) {
    char buf[0x68];
    __builtin_strcpy(buf, "tables/");
    fn_80190CB4(buf, name);
    for (int i = 0; buf[i]; i++) {
        if (buf[i] == '.') { buf[i] = 0; break; }
    }
    fn_80190CB4(buf, ".tbd");
    fn_801CE860(*s, buf);
    return 1;
}
