#include "port/types.h"
#include "game/vtab.h"
struct P { U32 n; S32 v4; GP(char) e; };
extern "C" void AnimPose__ClearBoneChannels(P* p)
{
    unsigned n = p->n;
    unsigned i = 0;
    char* e = p->e;
    if (i >= n) return;
    e += 0x24;
    do {
        *(S32*)e = -1;
        i++;
        e += 0x2c;
    } while (i < p->n);
}
