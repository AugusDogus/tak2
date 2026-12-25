#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; GP(void) v4; GP(char) e; U32 n; };
extern "C" { void fn_80229490(void* p, int a); }
extern "C" void CollisionVolumeSet__DebugDraw(O* o, int a)
{
    unsigned i = 0;
    fn_80229490(o->v4, 6);
    if (i < o->n) {
        int off = 0;
        do {
            i++;
            char* t = (char*)off;
            t += (int)o->e;
            fn_80229490(t + 4, a);
            off += 0x5c;
        } while (i < o->n);
    }
}
