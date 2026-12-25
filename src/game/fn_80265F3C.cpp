#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382340[];
void fn_80265AF8(void* o, int flags);
}
struct Ch { virtual void Free(int flags); };   // vptr at +0, slot 0
// Destructor: restores the table, releases the child (+0x34) and runs the base.
extern "C" void EnvSoundPoint__Destroy(char* o, int flags)
{
    Ch* c = PORT_F(Ch*, o, 0x34);
    PORT_F(char*, o, 0x28) = lbl_80382340;
    if (c) c->Free(3);
    fn_80265AF8(o, flags);
}
