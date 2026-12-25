#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382E08[];
void PathGroup__Destroy(void* p, int v);
}
struct Ch { char d[0x14]; virtual void Free(int flags); };   // vptr at +0x14, slot 0
// Destructor: restores the table, releases the 32 slots (+8..) and the owner (+0), frees the object when bit 0 of the flags is set.
extern "C" void PathManager__Destroy(char* o, int flags)
{
    PORT_F(char*, o, 0x98) = lbl_80382E08;
    char* p = o + 8;
    int n = 0x20;
    do {
        char* s = PORT_F(char*, p, 0);
        p += 4;
        if (s) PathGroup__Destroy(s, 3);
    } while (--n);
    Ch* c = PORT_F(Ch*, o, 0);
    if (c) c->Free(3);
    if (flags & 1) delete o;
}
