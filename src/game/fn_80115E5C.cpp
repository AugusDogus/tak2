// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=4 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=1,0x80404EDC=0x92100000,0x921000f8=2 PPC_RET=fn_801C9E8C=1
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=8 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=5 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=6 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=7 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=3 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=1 PPC_RET=fn_801C9E8C=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=9 PPC_RET=fn_801C9E8C=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ZEROSTACK=1 PPC_POKE=a1+0x60fc=0,0x80404EDC=0x92100000,0x921000f4=4 PPC_RET=fn_801C9E8C=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int fn_8018E650(char*, const char*, ...);              // sprintf
int fn_801C9E8C(char*, char*, int, float);            // play a named animation on the rider
extern const char lbl_8035FAF8[];                     // "jib_%s"
extern const char lbl_8035FB00[];                     // "jbv_%s"
extern const char lbl_8035FB08[];                     // "TLA_%s"
extern const char lbl_8035FB10[];                     // "flo_%s"
extern const char lbl_8035FB18[];                     // "fau_%s"
extern const char lbl_8035FB20[];                     // "dju_%s"
extern const char lbl_8035FB28[];                     // "loc_%s"
}
struct Hud { char pad[0xf4]; S32 zone[1]; };          // zone kind per level
extern Hud* lbl_80404EDC;                             // HUD
// Plays a rider animation named after the level's zone (jib_/jbv_/TLA_/flo_/fau_/dju_/loc_ prefix); for other
// zones the plain name is tried first. Falls back to the prefixed name, then to the plain one. Always returns 1.
// (The original passes the never-written prefixed buffer for the fallback of an unknown zone.)
extern "C" int fn_80115E5C(char* o, char* name, float t)
{
    S32 r = 0;
    char buf[0x40];
    switch (lbl_80404EDC->zone[F(S32, o, 0x60fc)]) {
    case 4: fn_8018E650(buf, lbl_8035FAF8, name); break;
    case 2: fn_8018E650(buf, lbl_8035FB00, name); break;
    case 8: fn_8018E650(buf, lbl_8035FB08, name); break;
    case 5: fn_8018E650(buf, lbl_8035FB10, name); break;
    case 6: fn_8018E650(buf, lbl_8035FB18, name); break;
    case 7: fn_8018E650(buf, lbl_8035FB20, name); break;
    case 3: fn_8018E650(buf, lbl_8035FB28, name); break;
    default: r = fn_801C9E8C(o + 0x6394, name, 1, t); break;
    }
    if (r == 0) {
        if (fn_801C9E8C(o + 0x6394, buf, 1, t) == 0) fn_801C9E8C(o + 0x6394, name, 1, t);
    }
    return 1;
}
