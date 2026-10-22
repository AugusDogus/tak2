#include "port/types.h"
struct S { S32 pad; S32 flag; char path[1]; };
extern "C" {
extern char lbl_803819F0[];
void fn_80190CB4(char*, const char*);
int fn_80190E70(char*);
}
extern "C" void fn_802601BC(S* s, const char* p)
{
    if (!p) {
        s->flag = 0;
    } else {
        s->flag = 1;
        char* d = s->path;
        int m;
        fn_80190CB4(d, p);
        m = fn_80190E70(d);
        m--;
        if (d[m] != 0x5c) fn_80190CB4(d, lbl_803819F0);
    }
}
