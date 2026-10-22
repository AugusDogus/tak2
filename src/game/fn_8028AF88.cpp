#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Slot { char a[0x1c]; V v; char d[0x10]; U32 id; char e[0x20]; };
extern "C" {
extern char lbl_803D6224[];
int fn_8019096C(void* a, void* b, int n);
}
extern "C" int fn_8028AF88(unsigned h, V* p)
{
    char* g = lbl_803D6224;
    Slot* s = (Slot*)((char*)PORT_F(char*, g, 4) + (h >> 16) * 0x5c);
    if (s->id != h) return 0;
    if (fn_8019096C(&s->v, p, 12)) {
        s->v = *p;
        PORT_F(S32, g, 0x4c) = 1;
    }
    return 1;
}
