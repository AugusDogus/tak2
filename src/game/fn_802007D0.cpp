// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Flag { S32 bits; };   // flag constants are one-member structs
extern "C" { extern const Flag lbl_80407054; }
struct Ent { S32 f0, flags, f8; Vec3f pos; char pad18[0x6c - 0x18]; };
struct Table {
    char pad[8];
    S32 count;
    char padc[0x3c - 0xc];
    GP(Ent) items;
    void SetPos(int i, const Vec3f& p)
    {
        if (i >= 0 && i < count) {
            items[i].f8 = 0;
            items[i].pos = p;
        }
    }
    void SetFlags(int i, Flag f) { if (i >= 0 && i < count) items[i].flags = f.bits; }
};
struct Obj { char pad[0x40c]; Table tab; char pad44c[0x5e8 - 0x44c]; S32 bits; S32 state; S32 cur; GP(Vec3f) recs; char pad5f8[0x630 - 0x5f8]; S32 f630; };
// Entry commit when bit 0 is set and state is non-zero: stores the pending record in the current entry and marks it with the global flag; clears both states.
extern "C" void fn_802007D0(Obj* o)
{
    if ((o->bits & 1) && o->state) {
        o->tab.SetPos(o->cur, o->recs[o->cur]);
        o->tab.SetFlags(o->cur, lbl_80407054);
        o->state = 0;
        o->f630 = 0;
    }
}
