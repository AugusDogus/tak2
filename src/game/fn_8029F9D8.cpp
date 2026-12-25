#include "port/types.h"
struct Rec { char pad[0x18]; S32 handle; };
struct Pool { S32 a; GP(Rec) recs; };
extern "C" {
extern char lbl_803D6F84[];
void IntrusiveList__Remove(void*, void*);
void IntrusiveList__PushFront(void*, void*);
}
extern "C" int EffectHandle__Release(int h)
{
    int ok;
    char* g = lbl_803D6F84;
    Rec* r = (Rec*)((char*)((Pool*)g)->recs + (h >> 16 & 0xffff) * 0x94);
    if (r->handle == h) {
        r->handle = 0;
        IntrusiveList__Remove(g + 0x18, r);
        IntrusiveList__PushFront(g + 8, r);
        ok = 1;
    } else
        ok = 0;
    return ok;
}
