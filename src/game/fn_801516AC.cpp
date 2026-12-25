#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
struct Flags { U32 on : 1; U32 rest : 31; };
extern "C" int fn_801516A4(V*);
// Saves (save != 0) or restores the top flag of the state, then tail-calls the base.
extern "C" int fn_801516AC(V* p, Flags* w, int save)
{
    if (save) w->on = PORT_F(Flags, p, 0x134).on;
    else {
        PORT_F(Flags, p, 0x134).on = w->on;
        p->F();
    }
    return fn_801516A4(p);
}
