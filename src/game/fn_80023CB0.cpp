#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB988(void*, void*, const char*, float);   // set script variable (float)
void fn_802AB940(void*, void*, const char*, int);     // set script variable (int)
void* fn_801BB8D8(int);                 // new
extern GP(char) lbl_804056D4;              // parameter database
extern char lbl_80347134[];                   // "NeedlzTVillageAI"
extern char lbl_80347130[];             // "var"
extern char lbl_80347550[];                   // vtable
extern char lbl_80347060[], lbl_8034706C[], lbl_8034707C[], lbl_80347094[], lbl_803470A0[], lbl_803470B0[];
extern char lbl_803470C0[], lbl_803470D0[], lbl_803470E0[], lbl_803470F0[], lbl_80347100[], lbl_80347110[];
}
struct AIParams {
    F32 rotateSpeed, getAmmoRunSpeed, ammoPickupDistSq;
    S32 ammoRefuel;
    F32 f10, f14, f18, f1c, f20, f24, f28;
    S32 hitsUntilDeath;
};
struct ParamSet {
    char pad[0x24];
    AIParams p;
};
extern "C" ParamSet* fn_801CD9DC(void*, const char*, int);   // find
extern "C" void fn_801CDA94(void*);                         // base ctor
extern "C" void fn_801CDB30(void*, const char*, const char*);
extern "C" void fn_801CDA84(void*, void*);                  // add

struct NewSet {
    char data[0x54];
    NewSet() {
        fn_801CDA94(this);
        F(void*, this, 0x18) = lbl_80347550;
    }
};

static inline ParamSet* FindOrCreate(char* db, const char* name, const char* type) {
    ParamSet* s = fn_801CD9DC(db, name, 0x30);
    if (!s) {
        s = (ParamSet*)new NewSet;
        fn_801CDB30(s, name, type);
        fn_801CDA84(db, s);
    }
    return s;
}

// Script (on): load the NeedlzTVillageAI parameter set (creating it if missing) into script variables.
extern "C" void fn_80023CB0(char* a, void* b) {
    int on = fn_802AB650(a, b) != 0;
    if (on) {
        ParamSet* s = FindOrCreate(lbl_804056D4, lbl_80347134, lbl_80347130);
        AIParams& p = s->p;
        fn_802AB988(a, b, lbl_80347060, p.rotateSpeed);
        fn_802AB988(a, b, lbl_8034706C, p.getAmmoRunSpeed);
        fn_802AB988(a, b, lbl_8034707C, p.ammoPickupDistSq);
        fn_802AB940(a, b, lbl_80347094, p.ammoRefuel);
        fn_802AB988(a, b, lbl_803470A0, p.f10);
        fn_802AB988(a, b, lbl_803470B0, p.f14);
        fn_802AB988(a, b, lbl_803470C0, p.f18);
        fn_802AB988(a, b, lbl_803470D0, p.f1c);
        fn_802AB988(a, b, lbl_803470E0, p.f20);
        fn_802AB988(a, b, lbl_803470F0, p.f24);
        fn_802AB988(a, b, lbl_80347100, p.f28);
        fn_802AB940(a, b, lbl_80347110, p.hitsUntilDeath);
    }
}
