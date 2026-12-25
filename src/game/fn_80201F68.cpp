#include "port/types.h"
#include "game/vtab.h"
struct XB {
    S32 f0;
    char pad[0x30 - 4];
    VS8(sa) VS8(sb) VS8(sc) VS8(sd) VS8(se) VS8(sf) VS1(sg)
    virtual void Do(void* o);
};
struct T { S32 a, b; };
struct O {
    char pad[0x30];
    GP(void) v30;
    char pad2[0x190 - 0x34];
    GP(void) v190;
    char pad3[0x1ac - 0x194];
    GP(void) v1ac;
    char pad4[0x3f4 - 0x1b0];
    S32 f3f4;
};
extern "C" {
extern char lbl_8037E8D8[];
extern char lbl_8037E8B8[];
extern char CSimple__vtable[];
extern char lbl_80373600[];
extern S32 kClass_Simple[];
extern S32 gShadows;
extern S32 lbl_804056EC;
XB* fn_80250C08(O*);
int fn_80250BD4(O*, int);
int fn_802E8364(int, S32*);
void fn_8020B464(O*, int, int, O*);
void EventListener__Destroy(char*, int);
void CProtagonist__dtor(O*, int);
}
extern "C" void CSimple__dtor(O* o, int a) {
    o->v190 = lbl_8037E8D8;
    o->v1ac = lbl_8037E8B8;
    o->v30 = CSimple__vtable;
    XB* x = fn_80250C08(o);
    if (x) {
        if ((x->f0 & kClass_Simple[1]) == kClass_Simple[0]) x->Do(o);
        fn_80250BD4(o, 0);
    }
    if (o->f3f4) {
        if (gShadows) fn_802E8364(gShadows, &o->f3f4);
    }
    if (lbl_804056EC) fn_8020B464(o, lbl_804056EC, 0, o);
    EventListener__Destroy((char*)o + 0x194, 0);
    o->v190 = lbl_80373600;
    CProtagonist__dtor(o, a);
}
