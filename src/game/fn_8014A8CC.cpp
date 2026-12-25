#include "port/types.h"
extern "C" char* strcpy(char*, const char*);
extern "C" char* strcat(char*, const char*);      // strcat
extern "C" int fn_801CE860(char*, char*);
extern "C" int fn_8014A8CC(char* p, const char* s)
{
    char buf[100];
    strcpy(buf, "tables/");
    strcat(buf, s);
    for (int i = 0; buf[i]; i++)
        if (buf[i] == '.') { buf[i] = 0; break; }
    strcat(buf, ".tbd");
    fn_801CE860(PORT_F(GP(char), p, 0), buf);
    return 1;
}
