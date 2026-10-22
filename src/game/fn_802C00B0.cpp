#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern U32 lbl_804060C0; }
extern "C" void fn_802C00B0(unsigned m)
{
    lbl_804060C0 = lbl_804060C0 & ~m;
}
