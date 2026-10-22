#include "port/types.h"
struct Rec { char pad[0x18]; S32 handle; };
struct Pool { S32 a; GP(Rec) recs; };
extern "C" {
extern char lbl_803D6F84[];
void fn_801B791C(void*, void*);
void fn_801B79F0(void*, void*);
}
extern "C" int fn_8029F9D8(int h)
{
    int ok;
    char* g = lbl_803D6F84;
    Rec* r = (Rec*)((char*)((Pool*)g)->recs + (h >> 16 & 0xffff) * 0x94);
    if (r->handle == h) {
        r->handle = 0;
        fn_801B791C(g + 0x18, r);
        fn_801B79F0(g + 8, r);
        ok = 1;
    } else
        ok = 0;
    return ok;
}
