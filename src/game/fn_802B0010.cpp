#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802B028C=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
struct Track { U16 frame; U16 left; S16 h4; S16 speed; U32 fl; S32 anim; S32 next; };
extern "C" {
short fn_802B01FC(Track*, int);
int fn_802B028C(Track*);
unsigned short fn_802AFE64(int);
}
extern "C" void fn_802B0010(Track* t, int dt)
{
    int n = fn_802B01FC(t, dt);
    if (!fn_802B028C(t)) {
        if (t->fl & 0x80) t->frame += n;
        t->left -= (int)__builtin_fabs((double)n);
        if (fn_802B028C(t)) t->fl &= ~2;
    } else if (!(t->fl & 0x800)) {
        int frame = t->frame + n;
        if (t->fl & 0x2000) {
            if (t->speed < 0) {
                if (frame < 0 && !((float)(int)t->frame <= 10.000001f)) frame = 0;
            } else {
                int len = fn_802AFE64(t->anim);
                if (frame > len && !((float)(int)t->frame >= (float)len - 10.000001f)) frame = len;
            }
        }
        t->frame = frame;
    }
}
