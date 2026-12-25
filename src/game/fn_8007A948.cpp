#include "port/types.h"
// ppcdiff-sweep: poke=0x92510000 PPC_POKE=a1+0x34c=0x92500000,0x92500000=0x92510000 PPC_SEEDSTUB=1 PPC_RET=fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92500000,0x92500000=0x92510000,0x92510000=0x12 PPC_RET=fn_802ABAD4=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92500000,0x92500000=0x92510000,0x92510000=0x12 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92500000,0x92500000=0x92510000,0x92510000=0x12 PPC_RET=fn_802ABAD4=1 PPC_RETSEQ=fn_802ABAD4=1/300/-5/128
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Colour whose assignment goes through Set and returns a copy, as in the original.
struct Colour {
    F32 r, g, b, a;
    Colour() {}
    Colour(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    Colour operator=(const Colour& o) { Set(o.r, o.g, o.b, o.a); return *this; }
};
// Dynamic light (0xbc bytes): colour, position, range; linked into the light list.
struct Light { Colour col; Vec3f pos; char pad[0x4c - 0x1c]; S32 f4c; F32 f50, f54, range; char pad2[0x70 - 0x5c]; U32 flags; char pad3[0xbc - 0x74];
    void SetPos(const Vec3f& p) { pos = p; }
};
extern "C" {
extern char lbl_803D617C[];              // light list
int fn_802ABAD4(char*, int, const char*);      // model int property
float fn_802ABB10(char*, int, const char*);    // model float property
void* memset(void*, int, unsigned);
void fn_802787E8(char*, Light*);
}
// Projectile light: darts (kinds 0xf-0x18) take an optional light colour from their model
// properties plus life time and damage; glowing shots (0x41, 0x5e-0x61; 0x45, 0x49, 0x57, 0x59,
// 0x5b-0x5d) get a fixed colour per kind (owns its literals).
extern "C" void fn_8007A948(char* o)
{
    int kind = **F(GP(S32)*, o, 0x34c);
    if (kind == 0x12 || kind == 0xf || kind == 0x11 || kind == 0x10 || kind == 0x13 ||
        kind == 0x18 || kind == 0x17 || kind == 0x14 || kind == 0x16 || kind == 0x15) {
        if (fn_802ABAD4(F(char*, F(char*, o, 0x374), 0x80), 3, "missileHasLight") == 1) {
            float r = fn_802ABAD4(F(char*, F(char*, o, 0x374), 0x80), 3, "lightRGBRed") * 0.003921569f;
            float g = fn_802ABAD4(F(char*, F(char*, o, 0x374), 0x80), 3, "lightRGBGreen") * 0.003921569f;
            float b = fn_802ABAD4(F(char*, F(char*, o, 0x374), 0x80), 3, "lightRGBBlue") * 0.003921569f;
            if (!(r >= 0.0f)) r = 0.0f;
            if (!(g >= 0.0f)) g = 0.0f;
            if (!(b >= 0.0f)) b = 0.0f;
            if (!(r <= 1.0f)) r = 1.0f;
            if (!(g <= 1.0f)) g = 1.0f;
            if (!(b <= 1.0f)) b = 1.0f;
            Colour col(r, g, b, 1.0f);
            Vec3f pos = F(Vec3f, o, 0x34);
            Light* l = (Light*)::operator new(sizeof(Light));
            memset(l, 0, sizeof(Light));
            l->col = col;
            l->f4c = 0;
            l->SetPos(pos);
            l->f50 = 0.0f;
            l->f54 = 0.0f;
            l->range = 0.3f;
            fn_802787E8(lbl_803D617C, l);
            F(Light*, o, 0x420) = l;
            l->flags |= 1;
        }
        F(float, o, 0x360) = F(float, o, 0x364) + fn_802ABB10(F(char*, F(char*, o, 0x374), 0x80), 3, "dartLife");
        F(float, o, 0x428) = fn_802ABB10(F(char*, F(char*, o, 0x374), 0x80), 3, "fDartDamage");
        F(int, o, 0x424) = 1;
        return;
    }
    if ((unsigned)(kind - 0x5e) <= 3 || kind == 0x41) {
        Colour col;
        switch (kind) {
        case 0x5e: col.Set(1.0f, 1.0f, 0.0f, 1.0f); break;
        case 0x5f: col.Set(0.0f, 1.0f, 0.0f, 1.0f); break;
        case 0x60: col.Set(1.0f, 0.0f, 0.0f, 1.0f); break;
        case 0x61: col.Set(0.75f, 0.75f, 1.0f, 1.0f); break;
        default: col.Set(1.0f, 1.0f, 1.0f, 1.0f); break;
        }
        Vec3f pos = F(Vec3f, o, 0x34);
        Light* l = (Light*)::operator new(sizeof(Light));
        memset(l, 0, sizeof(Light));
        l->col = col;
        l->f4c = 0;
        l->SetPos(pos);
        l->f50 = 0.0f;
        l->f54 = 0.0f;
        l->range = 1.0f;
        fn_802787E8(lbl_803D617C, l);
        F(Light*, o, 0x420) = l;
        l->flags |= 1;
        return;
    }
    if (kind == 0x45 || kind == 0x57 || kind == 0x59 || kind == 0x49 || kind == 0x5b || kind == 0x5c || kind == 0x5d) {
        Colour col;
        switch (kind) {
        case 0x45: case 0x49: case 0x5b: col.Set(0.59f, 0.92f, 0.99f, 1.0f); break;
        case 0x57: case 0x59: col.Set(0.51f, 0.86f, 0.1f, 1.0f); break;
        case 0x5c: col.Set(0.93f, 0.39f, 0.97f, 1.0f); break;
        case 0x5d: col.Set(1.0f, 0.65f, 0.18f, 1.0f); break;
        default: col.Set(1.0f, 1.0f, 1.0f, 1.0f); break;
        }
        Vec3f pos = F(Vec3f, o, 0x34);
        Light* l = (Light*)::operator new(sizeof(Light));
        memset(l, 0, sizeof(Light));
        l->col = col;
        l->f4c = 0;
        l->SetPos(pos);
        l->f50 = 0.0f;
        l->f54 = 0.0f;
        l->range = 0.5f;
        fn_802787E8(lbl_803D617C, l);
        F(Light*, o, 0x420) = l;
        l->flags |= 1;
    }
}
