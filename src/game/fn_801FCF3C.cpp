#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_8037E7E8[]; void Heap_Delete(void* p); }
struct Ch { char d[0x14]; virtual void Free(int flags); };   // vptr at +0x14, slot 0
// Destructor: restores the table, releases the two children (+8, +0xc) and frees the object when bit 0 of the flags is set.
extern "C" void fn_801FCF3C(char* o, int flags)
{
    PORT_F(char*, o, 0xa0) = lbl_8037E7E8;
    Ch* a = PORT_F(Ch*, o, 8);
    if (a) a->Free(3);
    Ch* b = PORT_F(Ch*, o, 0xc);
    if (b) b->Free(3);
    if (flags & 1) delete o;
}
