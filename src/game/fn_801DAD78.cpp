#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801D59D4(char* o);
}
extern "C" struct Blk* fn_801D5FBC(void* o, int ch, int stop);
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS6(f) virtual void Slot46(); };
// Marks the entry's data block and runs its slot 46.
extern "C" void fn_801DAD78(void* o, int ch)
{
    Blk* e = fn_801D5FBC(o, ch, 0);
    fn_801D59D4(PORT_F(char*, (char*)e, 0x80));
    e->Slot46();
}
