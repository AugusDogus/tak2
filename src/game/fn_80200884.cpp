// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct Flag { S32 bits; };   // flag constants are one-member structs
struct V3 { S32 x, y, z; };
struct Rec { S32 f0, flag, f8; V3 pos; char pad[0x6c - 0x18]; };
struct List {
    char pad0[8]; S32 count; char pad[0x3c - 0xc]; GP(Rec) recs;
    void SetPos(int i, const V3& p)
    {
        if (i >= 0 && i < count) {
            recs[i].f8 = 0;
            recs[i].pos = p;
        }
    }
    void SetFlag(int i, int g) { if (i >= 0 && i < count) recs[i].flag = g; }
};
struct O {
    char pad[0x40c]; List list; char pad2[0x5e8 - 0x40c - sizeof(List)];
    S32 f5e8, f5ec, cur; GP(V3) pts; char pad3[0x630 - 0x5f8]; S32 f630;
};
extern "C" { extern const Flag lbl_80407054; void fn_8020099C(O* o, int); }
// As fn_802007D0 but without the state test, then calls fn_8020099C.
extern "C" void fn_80200884(O* o, int pa4)
{
    if (o->f5e8 & 1) {
        o->list.SetPos(o->cur, o->pts[o->cur]);
        o->list.SetFlag(o->cur, lbl_80407054.bits);
        o->f5ec = 0;
        o->f630 = 0;
        fn_8020099C(o, pa4);
    }
}
