#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_803803C8[]; }
struct Ob { char d[0x30]; VS8(a) virtual int Query(); };   // slot 8
// Stores the value at +0x114 when above the limit, else refreshes +0x8c from the virtual.
extern "C" void CActor_MarkForDeath(char* o, float f)
{
    if (f > lbl_803803C8[0]) PORT_F(F32, o, 0x114) = f;
    else PORT_F(S32, o, 0x8c) = ((Ob*)o)->Query();
}
