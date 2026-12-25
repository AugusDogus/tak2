#include "port/types.h"
extern "C" { char* strcat(char*, const char*); int fn_801CE860(void*, char*); }
extern "C" int fn_801B507C(GP(void)* s, const char* name) {
    char buf[0x68];
    __builtin_strcpy(buf, "tables/");
    strcat(buf, name);
    for (int i = 0; buf[i]; i++) {
        if (buf[i] == '.') { buf[i] = 0; break; }
    }
    strcat(buf, ".tbd");
    fn_801CE860(*s, buf);
    return 1;
}
