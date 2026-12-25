#include "port/types.h"
#include "game/vtab.h"
struct Part { char p0[0xfc]; S32 fc; };
struct Mg { virtual int S0(void*); };
struct Vb {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS2(h) virtual void S50();   // entry 50 (+0x198)
};
struct Obj : Vb {
    char p34[0x80 - 0x34];
    GP(Part) part;      // 0x80
    char p84[0x114 - 0x84];
    F32 f114;
    char p118[0x248 - 0x118];
    S32 f248, f24c, f250, f254, f258, f25c, f260;
    char p264[0x3ec - 0x264];
    S32 f3ec, f3f0;
};
struct Clock { F32 now; char pad[0x20]; };
extern "C" {
extern GP(Mg) gWorldObj3818;
extern S32 gActorMgr;
extern Clock lbl_803D5278;
void CSimple_UpdateCollisionMask(Obj*);
void fn_80253EE0(int, void*);
void fn_80253F04(int, void*);
void ts_Advance(Part*, int, unsigned);
}
extern "C" void fn_8020973C(Obj* o)
{
    o->f3ec = gWorldObj3818->S0((char*)o + 0x34);
    int r = 0;
    if (o->f248 != 0 || o->f3ec <= o->f3f0 || !(o->f114 <= 0.0f))
        r = 1;
    if (o->f24c == 0) {
        o->f250 = r;
        CSimple_UpdateCollisionMask(o);
    }
    if (o->f250 == 0 && o->f24c == 0)
        o->S50();
    if (o->f258 == 0 && o->f254 != o->f250) {
        if (o->f250) {
            fn_80253EE0(gActorMgr, o);
            o->f254 = 1;
        } else {
            fn_80253F04(gActorMgr, o);
            o->f254 = 0;
        }
    }
    if (o->f250) {
        if (o->part->fc)
            ts_Advance(o->part, 3, (U16)(lbl_803D5278.now * 300.0f + 0.5f));
        o->f260 = 0;
    }
}
