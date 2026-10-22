#include "port/types.h"
#include "game/vtab.h"
struct Q { char a[0x28]; F32 f; char b[4]; S32 pad[1]; };
struct Ent { U32 id; char a[4]; U16 fl; char b[0x2a]; GP(char) p34; S32 n; char c[0x50]; };
extern "C" {
extern GP(Ent) lbl_803D7090[];
extern F32 lbl_80384138[];
}
extern "C" void fn_802A4C90(unsigned h)
{
    Ent* e = &lbl_803D7090[0][h >> 16];
    if (e->id != h) return;
    unsigned short f = e->fl;
    if ((f & 0x94) == 0x14) return;
    int i = 0;
    unsigned short f2 = f | 0x14;
    f2 &= 0xff7f;
    e->fl = f2;
    if (i < e->n) {
        float k = lbl_80384138[0];
        int off = 0;
        do {
            char* t = (char*)off;
            t += (int)e->p34;
            *(F32*)(t + 0x28) = k;
            i++;
            off += 0x30;
        } while (i < e->n);
    }
}
