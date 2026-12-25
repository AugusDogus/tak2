#include "port/types.h"
struct S { S32 pad; S32 flag; char path[1]; };
extern "C" {
extern char lbl_803819F0[];
int strcat(char*, const char*);
int strlen(char*);
}
extern "C" void fn_802601BC(S* s, const char* p)
{
    if (!p) {
        s->flag = 0;
    } else {
        s->flag = 1;
        char* d = s->path;
        int m;
        strcat(d, p);
        m = strlen(d);
        m--;
        if (d[m] != 0x5c) strcat(d, lbl_803819F0);
    }
}
