#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000 PPC_POKE=0x803C64B8=0x34,0x92600028=0x3fc00000,0x9260002c=0x40000000,a1+0x3a4=0x92700000,0x92700028=0x40200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000 PPC_POKE=0x803C64B8=0x42,0x92600028=0x3fc00000,0x9260002c=0x40000000,a1+0x3a4=0x92700000,0x92700028=0x40200000
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_80373740[], lbl_8036E668[], lbl_8036E688[], lbl_8036EAB8[];   // vtables
extern char lbl_80371FE0[], lbl_80371128[], lbl_80370C60[];                   // vtables
extern S32 lbl_803A693C;                 // heap selector
extern S32 lbl_803C64B8;                 // current level id
extern GP(char) lbl_80404F64;               // the world
extern GP(char) lbl_80404F68;
extern GP(char) lbl_80405774;
extern GP(char) lbl_80405750;
extern GP(char) lbl_80405754;
extern GP(char) lbl_80405780;
extern GP(char) lbl_8040577C;
extern GP(char) lbl_8040572C;
extern GP(char) lbl_804056B0;
void fn_801CA3F4(char*);
void fn_800865B8(char*);
void fn_802577A0(char*);
void fn_8021B728(char*);
void fn_80256DA0(char*);
void fn_802567C4(char*);
void fn_802F7794(char*);
void fn_802F1F68(char*);
void fn_802EC3B4(char*);
void fn_802F5748(char*);
void fn_80057EF0(char*);
void fn_80214700(char*);
void fn_801006E4(char*);
void fn_80218648(char*);
void fn_80217E7C(char*);
void fn_80100E6C(char*);
void fn_801007C4(char*);
void fn_80217068(char*);
void fn_80217384(char*);
void fn_802175A0(char*);
void fn_801000AC(char*, int);
void fn_80101FA8(char*);
void fn_800F48C8(char*);
void fn_800FF7B8(char*);
void fn_800FFE44(char*);
void fn_80102180(char*);
void fn_80104CDC(char*);
void fn_80106A6C(char*);
void fn_8000512C(char*);
void fn_801CD438(char*);
int fn_801BA014(int);                    // select heap, returns the previous one
char* fn_80058290(void*);
void fn_8003DCC8(char*);
void fn_802D208C(char*);                 // sprite widget ctor
char* fn_80043BDC(char*);
void fn_802CE2C4(char*);
void fn_80309170(void);
}
// Construct a two-element member array.
#define EACH2(p, stride, call) for (int i_ = 0; i_ < 2; i_++) { char* e_ = (p) + i_ * (stride); call; }   /* call names e_ (a bare function name would be a function address to the port converter) */

// World constructor: base/derived vtables, the per-player member arrays (two of each), the HUD
// and the menu screens (allocated from the selected heap), then the initial state: no players
// yet, camera/fog defaults, per-checkpoint tables cleared, and the global shortcuts
// (lbl_80404F64 = this, plus the subsystem pointers) (owns its literals).
extern "C" char* fn_80064770(char* o, int a1, char* level)
{
    F(GP(char), o, 0) = lbl_80373740;
    fn_801CA3F4(o + 4);
    F(GP(char), o, 0x1c) = lbl_8036E668;
    F(GP(char), o, 0) = lbl_8036E688;
    fn_800865B8(o + 0x20);
    F(S32, o, 0x39c) = a1;
    F(GP(char), o, 0x3a0) = level;
    fn_802577A0(o + 0x410);
    fn_8021B728(o + 0x534);
    fn_80256DA0(o + 0x1638);
    fn_802567C4(o + 0x164c);
    F(S32, o, 0x1678) = 0;
    F(S32, o, 0x1674) = 0;
    F(S32, o, 0x1680) = 0;
    F(S32, o, 0x167c) = 1;
    EACH2(o + 0x1684, 0x228, fn_802F7794(e_));
    fn_802F1F68(o + 0x1ae0);
    fn_802EC3B4(o + 0x1b58);
    fn_802F5748(o + 0x1bac);
    fn_80057EF0(o + 0x1bf0);
    EACH2(o + 0x1c10, 0xe0, fn_80214700(e_));
    EACH2(o + 0x1dd0, 0x410, fn_801006E4(e_));
    for (int i = 0; i < 2; i++) {
        fn_80218648(o + 0x25f0 + i * 0x5c);
        F(GP(char), o + 0x25f0 + i * 0x5c, 0xc) = lbl_8036EAB8;
    }
    EACH2(o + 0x26a8, 0x38, fn_80217E7C(e_));
    EACH2(o + 0x2718, 0x198, fn_80100E6C(e_));
    EACH2(o + 0x2a48, 0x3c, fn_801007C4(e_));
    EACH2(o + 0x2ac0, 0x24, fn_80217068(e_));
    EACH2(o + 0x2b08, 0x44, fn_80217384(e_));
    EACH2(o + 0x2b90, 0x60, fn_802175A0(e_));
    for (int i = 0; i < 2; i++) fn_801000AC(o + 0x2c50 + i * 0x44, 0);
    EACH2(o + 0x2cd8, 0x20, fn_80101FA8(e_));
    EACH2(o + 0x2d18, 0x260, fn_800F48C8(e_));
    EACH2(o + 0x31d8, 0x44, fn_800FF7B8(e_));
    EACH2(o + 0x3260, 0x38, fn_800FFE44(e_));
    EACH2(o + 0x32d0, 0x12c, fn_80102180(e_));
    EACH2(o + 0x3528, 0x6c, fn_80104CDC(e_));
    EACH2(o + 0x3600, 0xb4, fn_80106A6C(e_));
    EACH2(o + 0x3768, 0x58, fn_8000512C(e_));
    fn_801CD438(o + 0x3818);

    int heap = fn_801BA014(lbl_803A693C);
    F(GP(char), o, 0x388c) = fn_80058290(::operator new(0x8ae04));
    F(GP(char), o, 0x3878) = 0;
    if (lbl_803C64B8 == 0x34 || lbl_803C64B8 == 0x42) {
        char* m = (char*)::operator new(0x34e8c);
        fn_8003DCC8(m);
        F(GP(char), m, 8) = lbl_80371FE0;
        for (int k = 0; k < 6; k++) fn_802D208C(m + 0x344e4 + k * 0x19c);
        F(GP(char), o, 0x3878) = m;
    }
    char* m2 = (char*)::operator new(0x5bd04);
    fn_80043BDC(m2);
    F(GP(char), m2, 0x198) = lbl_80371128;
    fn_802CE2C4(m2 + 0x46668);
    fn_802CE2C4(m2 + 0x51174);
    F(GP(char), o, 0x387c) = m2;
    char* m3 = (char*)::operator new(0x466f0);
    fn_80043BDC(m3);
    F(GP(char), o, 0x3880) = m3;
    F(GP(char), m3, 0x198) = lbl_80370C60;
    fn_801BA014(heap);

    F(S32, o, 0x34) = 0;
    F(S32, o, 0x3c) = 1;
    F(S32, o, 0x38) = 0;
    F(S32, F(GP(char), o, 0x388c), 0x6cf28) = 0;
    F(S32, F(GP(char), o, 0x388c), 0x6cf34) = 0;
    lbl_80404F64 = o;
    F(S32, o, 0x38b8) = 2;
    F(F32, o, 0x38cc) = 0.7f;
    F(S32, o, 0x3b0) = 0;
    F(S32, o, 0x3e4) = 0;
    F(S32, o, 0x3f8) = 0;
    F(S32, o, 0x3898) = 0;
    F(S32, o, 0x38b4) = 0;
    F(S32, o, 0x38c0) = 0;
    F(S32, o, 0x38c4) = 0;
    F(S32, o, 0x38c8) = 0;
    F(S32, o, 0x3d8) = 0;
    F(S32, o, 0x3a4) = 0;
    F(S32, o, 0x3a8) = 0;
    F(S32, o, 0x3ac) = 0;
    for (unsigned i = 0; i < F(U32, F(GP(char), o, 0x3a0), 0x10); i++) {
        ((F32*)(o + 0x389c))[i] = 0.5f;
        for (int j = 0; j < 20; j++) {
            F32* v = (F32*)(o + 0x74 + i * 0xf0 + j * 0xc);
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            ((F32*)(o + 0x254))[i * 20 + j] = 0.0f;
            ((S32*)(o + 0x2f4))[i * 20 + j] = 0;
        }
    }
    F(S32, o, 0x28) = 0;
    F(F32, o, 0x3cc) = 0.0f;
    F(S32, o, 0x38ac) = 0;
    F(S32, o, 0x38b0) = 0;
    F(S32, o, 0x40) = 0;
    F(S32, o, 0x3888) = 0;
    F(S32, o, 0x38dc) = 0;
    F(S32, o, 0x3b4) = 0;
    F(F32, o, 0x3b8) = 0.0f;
    F(F32, o, 0x3bc) = 0.0f;
    F(F32, o, 0x3c8) = 0.0f;
    F(F32, o, 0x3c4) = F(F32, F(GP(char), o, 0x3a0), 0x2c);
    F(S32, o, 0x530) = 0;
    F(F32, o, 0x3c0) = F(F32, F(GP(char), o, 0x3a0), 0x28);
    F(F32, o, 0x3fc) = 1.0f;
    F(F32, o, 0x400) = 0.95f;
    F(S32, o, 0x52c) = 0;
    F(F32, o, 0x404) = 1.0f;
    F(F32, o, 0x408) = 0.95f;
    for (unsigned i = 0; i <= 1; i++) {
        ((GP(char)*)(o + 0x3dc))[i] = 0;
        ((S32*)(o + 0x3e8))[i] = 3;
    }
    for (unsigned i = 0; i <= 1; i++) {
        ((S32*)(o + 0x3f0))[i] = 0;
        F32* p = (F32*)(o + 0x54 + i * 0xc);
        p[1] = 0.0f;
        float x = (float)(i * 3);
        p[2] = x;
        p[0] = x;
        ((F32*)(o + 0x6c))[i] = 0.0f;
    }
    lbl_80405774 = o + 0x410;
    lbl_80405750 = o + 0x534;
    lbl_80405754 = o + 0x538;
    lbl_80405780 = o + 0x1638;
    lbl_8040577C = o + 0x164c;
    lbl_8040572C = o + 0x1c10;
    lbl_804056B0 = o + 0x3818;
    F(S32, o, 0x38bc) = 0;
    F(S32, o, 0x2c) = 0;
    F(S32, o, 0x38f4) = 0;
    F(S32, o, 0x38f8) = 0;
    F(S32, o, 0x38fc) = 0;
    lbl_80404F68 = o;
    F(S32, o, 0x3904) = 0;
    F(S32, o, 0x3874) = 0;
    fn_80309170();
    return o;
}
