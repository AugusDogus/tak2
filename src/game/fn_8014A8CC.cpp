#include "port/types.h"
extern "C" char* strcpy(char*, const char*);
extern "C" char* fn_80190CB4(char*, const char*);      // strcat
extern "C" void fn_801CE860(char*, char*);
extern "C" int fn_8014A8CC(char* p, const char* s)
{
    char buf[100];
    strcpy(buf, "tables/");
    fn_80190CB4(buf, s);
    for (int i = 0; buf[i]; i++)
        if (buf[i] == '.') { buf[i] = 0; break; }
    fn_80190CB4(buf, ".tbd");
    fn_801CE860(PORT_F(GP(char), p, 0), buf);
    return 1;
}
