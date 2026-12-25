#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int ts_PopInt(void*, void*);
void ts_SetVarFloat(void*, void*, const char*, float);   // set script variable (float)
void ts_SetVarInt(void*, void*, const char*, int);     // set script variable (int)
void* Heap_New(int);                 // new
extern GP(char) gTuning;              // parameter database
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
extern "C" ParamSet* TuningTable__FindByName(void*, const char*, int);   // find
extern "C" int fn_801CDA94(void*);                         // base ctor
extern "C" void TuningTable__Load(void*, const char*, const char*);
extern "C" void fn_801CDA84(void*, void*);                  // add

struct NewSet {
    char data[0x54];
    NewSet() {
        fn_801CDA94(this);
        F(void*, this, 0x18) = lbl_80347550;
    }
};

static inline ParamSet* FindOrCreate(char* db, const char* name, const char* type) {
    ParamSet* s = TuningTable__FindByName(db, name, 0x30);
    if (!s) {
        s = (ParamSet*)new NewSet;
        TuningTable__Load(s, name, type);
        fn_801CDA84(db, s);
    }
    return s;
}

// Script (on): load the NeedlzTVillageAI parameter set (creating it if missing) into script variables.
extern "C" void TVillage__GetNeedlzParameters(char* a, void* b) {
    int on = ts_PopInt(a, b) != 0;
    if (on) {
        ParamSet* s = FindOrCreate(gTuning, lbl_80347134, lbl_80347130);
        AIParams& p = s->p;
        ts_SetVarFloat(a, b, lbl_80347060, p.rotateSpeed);
        ts_SetVarFloat(a, b, lbl_8034706C, p.getAmmoRunSpeed);
        ts_SetVarFloat(a, b, lbl_8034707C, p.ammoPickupDistSq);
        ts_SetVarInt(a, b, lbl_80347094, p.ammoRefuel);
        ts_SetVarFloat(a, b, lbl_803470A0, p.f10);
        ts_SetVarFloat(a, b, lbl_803470B0, p.f14);
        ts_SetVarFloat(a, b, lbl_803470C0, p.f18);
        ts_SetVarFloat(a, b, lbl_803470D0, p.f1c);
        ts_SetVarFloat(a, b, lbl_803470E0, p.f20);
        ts_SetVarFloat(a, b, lbl_803470F0, p.f24);
        ts_SetVarFloat(a, b, lbl_80347100, p.f28);
        ts_SetVarInt(a, b, lbl_80347110, p.hitsUntilDeath);
    }
}
