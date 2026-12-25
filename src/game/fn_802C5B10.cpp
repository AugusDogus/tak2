#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; GP(unsigned char) p; };
extern "C" void DebugConsole__Fill(O* o, unsigned char a, unsigned char b)
{
    if (!o->v0) return;
    int i = 0;
    int cnt = 0xd70;
    do {
        o->p[i] = a;
        char* q = (char*)i;
        q += (int)o->p;
        q[1] = b;
        i += 2;
    } while (--cnt);
}
