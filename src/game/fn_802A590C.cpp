#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; char c[4]; S32 v10; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 fl; };
extern "C" {
void AnimScript__SetLabelAddress(O* o, int i, int j);
}
extern "C" void ts_StartScript(O* o, int i, unsigned v, int flag)
{
    if (!flag) {
        if ((o->s[i]->h0a & 0xff00) == (v & 0xff00)) return;
    }
    unsigned f = o->fl & 0x20000000;
    if (f) return;
    Sl* s = o->s[i];
    if (s) {
        s->b9 = -1;
        s->b8 = -1;
    }
    AnimScript__SetLabelAddress(o, i, v >> 8);
    s->v10 = f;
    s->h0a = v;
}
