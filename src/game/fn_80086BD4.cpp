#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3i { S32 x, y, z; };
struct KindName { GP(char) name; S32 kind; };
struct KindDef { S32 kind; U32 flags; };
struct Cols { S32 c[4]; };
extern "C" {
extern char lbl_803D55F4[];
extern KindName lbl_803A0198[];
extern KindDef lbl_803A01D8[];
extern Cols lbl_80354F08;
extern char lbl_80354EEC[], lbl_80354EF8[], lbl_80354F04[], lbl_80354F18[], lbl_80354F2C[], lbl_80354F38[];
extern char lbl_80354F48[], lbl_80354F60[];
extern char lbl_8034BB90[];
extern U32 lbl_80405C00;
int fn_801E2198(char*);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, char*);
unsigned fn_801E1E04(char*, char*, char*);
char* fn_801E1E58(char*, char*, char*);
int fn_80190E70(const char*);
int fn_80190C20(const char*, const char*);
char* fn_80068908(void*);
void fn_80190DEC(char*, const char*);
void fn_80190CB4(char*, const char*);
void fn_80205134(char*, float, float, float);
void fn_80191044(char*, const char*, int);
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; };
extern "C" Globals* lbl_80404F64;
// Pickup/device setup from its instance settings ("device_info"): kind by object name, kind
// definition, colour bit, kind 4 totems (extra count, world-15/17 setting name), kind 7 link name;
// floating ones remember their rest position (owns its literal).
extern "C" int fn_80086BD4(char* o)
{
    int k = 0;
    F(int, o, 0x4ec) = 0;
    F(KindDef*, o, 0x4f4) = 0;
    F(int, o, 0x534) = 0;
    if (!fn_801E2198(o)) return 0;
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, lbl_80354EEC);
    char* name = o + 0x1b8;
    if (name) {
        int i = 0;
        while (fn_80190E70(lbl_803A0198[i].name) && fn_80190C20(name, lbl_803A0198[i].name)) i++;
        if (fn_80190E70(lbl_803A0198[i].name)) F(int, o, 0x4ec) = lbl_803A0198[i].kind;
    }
    for (; lbl_803A01D8[k].kind; k++)
        if (lbl_803A01D8[k].kind == F(int, o, 0x4ec)) {
            F(KindDef*, o, 0x4f4) = &lbl_803A01D8[k];
            break;
        }
    if (!F(KindDef*, o, 0x4f4)) F(KindDef*, o, 0x4f4) = &lbl_803A01D8[k];
    F(unsigned, o, 0x4f0) = 0;
    unsigned c = fn_801E1E04(lbl_803D55F4, lbl_80354EF8, lbl_80354F04);
    if (c <= 0x1f) F(unsigned, o, 0x4f0) = 1 << c;
    F(int, o, 0x4f8) = 0;
    F(char, o, 0x4fc) = lbl_8034BB90[0];
    switch (F(int, o, 0x4ec)) {
    case 4: {
        Cols cols = lbl_80354F08;
        F(int, o, 0x4f0) = cols.c[c];
        F(int, o, 0x4f8) = fn_801E1E04(lbl_803D55F4, lbl_80354F18, lbl_80354F2C);
        F(int, o, 0x53c) = 0;
        int w = lbl_80404F64->info->world;
        int f = 0;
        if (w == 15 || w == 17) f = 1;
        F(int, o, 0x540) = f;
        if (f) {
            fn_80190DEC(o + 0x544, fn_80068908(lbl_80404F64));
            fn_80190CB4(o + 0x544, lbl_80354F38);
        }
        F(unsigned, o, 0x10) |= lbl_80405C00;
        fn_80205134(o, 0.0f, 0.0f, 0.0f);
        break;
    }
    case 7: {
        char* s = fn_801E1E58(lbl_803D55F4, lbl_80354F48, lbl_80354F60);
        if (s) {
            fn_80191044(o + 0x4fc, s, 0x20);
            F(char, o, 0x51b) = 0;
        }
        break;
    }
    }
    if (F(KindDef*, o, 0x4f4)->flags & 4) {
        F(float, o, 0x528) = 0.0f;
        F(V3i, o, 0x51c) = F(V3i, o, 0x34);
        F(float, o, 0x52c) = 0.0f;
        F(float, o, 0x530) = 0.0f;
    }
    return 1;
}
