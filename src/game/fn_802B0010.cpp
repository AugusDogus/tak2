#include "port/types.h"
struct Track { U16 frame; U16 left; S16 h4; S16 speed; U32 fl; S32 anim; S32 next; };
extern "C" {
short Animation__ApplyRate(Track*, int);
int Animation__TryLoop(Track*);
unsigned short Animation__GetLength(int);
}
extern "C" void fn_802B0010(Track* t, int dt)
{
    int n = Animation__ApplyRate(t, dt);
    if (!Animation__TryLoop(t)) {
        if (t->fl & 0x80) t->frame += n;
        t->left -= (int)__builtin_fabs((double)n);
        if (Animation__TryLoop(t)) t->fl &= ~2;
    } else if (!(t->fl & 0x800)) {
        int frame = t->frame + n;
        if (t->fl & 0x2000) {
            if (t->speed < 0) {
                if (frame < 0 && !((float)(int)t->frame <= 10.000001f)) frame = 0;
            } else {
                int len = Animation__GetLength(t->anim);
                if (frame > len && !((float)(int)t->frame >= (float)len - 10.000001f)) frame = len;
            }
        }
        t->frame = frame;
    }
}
