// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct TexAnim { char pad[0xc]; U32 frameCount; };
struct TexState { char pad[0xc]; U16 frame; char pad2[2]; GP(TexAnim) anim; };
extern "C" void fn_802B742C(TexState* s, unsigned short frame)
{
    if (s->anim != 0) {
        while (frame >= s->anim->frameCount)
            frame -= s->anim->frameCount;
    }
    s->frame = frame;
}
