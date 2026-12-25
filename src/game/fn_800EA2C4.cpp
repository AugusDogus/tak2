#include "port/types.h"
extern "C" char* strcpy(char*, const char*);
extern "C" char* fn_80190CB4(char*, const char*);
extern "C" int fn_801CE860(GP(char), char*);
struct Tbl { GP(char) sys; };
extern "C" int fn_800EA2C4(Tbl* p, const char* s) {
    char buf[100];
    strcpy(buf, "tables/");
    fn_80190CB4(buf, s);
    for (int i = 0; buf[i]; i++) {
        if (buf[i] == '.') {
            buf[i] = 0;
            break;
        }
    }
    fn_80190CB4(buf, ".tbd");
    fn_801CE860(p->sys, buf);
    return 1;
}
