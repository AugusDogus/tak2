// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct V3 { S32 x, y, z; };
struct Flag { S32 bits; };   // flag constants are one-member structs
struct Node { S32 a; S32 flags; S32 parent; V3 local; char pad[0x6c - 0x18]; };
struct Sim {
    char pad0[8]; S32 count; char pad1[0x3c - 0xc]; GP(Node) nodes; char pad2[0x5e8 - 0x40c - 0x40];
    void Pin(int i, int parent, const V3& p) {
        if (i >= 0 && i < count) { nodes[i].parent = parent; nodes[i].local = p; }
    }
    void SetFlags(int i, int f) { if (i >= 0 && i < count) nodes[i].flags = f; }
};
struct Rope {
    char pad0[0x40c]; Sim sim;
    S32 flags; S32 state; S32 cur; GP(V3) pts; char pad1[0x630 - 0x5f8]; S32 mode;
};
extern "C" { extern const Flag lbl_80407054; void fn_8024FBB0(void* m, void* t, int v);}
// As fn_80200884 but ends with fn_8024FBB0(member, table, 10) and clears the states afterwards.
extern "C" void fn_80200E94(Rope* o)
{
    if (o->flags & 1) {
        o->sim.Pin(o->cur, 0, o->pts[o->cur]);
        o->sim.SetFlags(o->cur, lbl_80407054.bits);
        fn_8024FBB0(&o->sim, o->pts, 10);
        o->state = 0;
        o->mode = 0;
    }
}
