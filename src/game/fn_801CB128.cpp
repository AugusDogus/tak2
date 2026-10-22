#include "port/types.h"
extern "C" {
void fn_801BBA44(void*);
int fn_80190E70(const char*);
void fn_80190DEC(char*, const char*);
}
extern "C" int fn_801CB128(GP(char)* p, const char* s)
{
    if (*p) delete[] *p;
    *p = 0;
    if (s) {
        *p = new char[fn_80190E70(s) + 2];
        if (!*p) return 0;
        fn_80190DEC(*p, s);
    }
    return 1;
}
