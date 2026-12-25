#include "port/types.h"
#include "game/vtab.h"
struct P { char a[9]; S8 b9; char c[0x2e]; GP(S32) t; };
extern "C" void AnimScript__MakeStackAbsolute(int v, P* p)
{
    S32* t = p->t;
    int i = p->b9;
    if (i < 0) return;
    int off = i * 4;
    do {
        char* e = (char*)off;
        e += (long)t;   // (long): 32-bit on the console, pointer-sized on the host (was (int): truncated the host pointer)
        int x = *(S32*)e;
        i--;
        *(S32*)e = v + x;
        off -= 4;
    } while (i >= 0);
}
