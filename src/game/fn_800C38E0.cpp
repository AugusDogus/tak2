#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
extern char lbl_8035C618[], lbl_8035C62C[], lbl_8035C640[];   // sounds
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800D0A18(char*, int, char*, char*);
void fn_800D3024(char*);
void fn_800D31D8(char*, Vec3f*, float, float);   // in a2=3
void fn_801C0BFC(char*, Vec3f*, int);    // sound at position
void fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Stamp(char* o)
{
    F(S32, o, 0x960) = 1;
    F(F32, o, 0x964) = lbl_803D527C;
}
// Hit reaction of the rider-carrying enemy (see fn_800CCF98): cry, flinch (airborne variant when o+0x92c == 4),
// health loss by attack kind, and in action 1 while airborne the riders are thrown off behind it.
extern "C" void fn_800C38E0(char* o)
{
    if (F(S32, o, 0x960) != 0) {
        F(S32, o, 0xa28) = 1;
        F(F32, o, 0xa34) = 0.1f;
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        return;
    }
    switch (F(S32, o, 0x934)) {
    case 0: {
        fn_801C0BFC(lbl_8035C618, (Vec3f*)(o + 0x34), 0);
        PORT_TEMP(Vec3f, src)(F(F32, o, 0xa54), F(F32, o, 0xa58), F(F32, o, 0xa5c));
        fn_800B5820(o, &src);
        if (F(S32, o, 0x92c) != 4) {
            fn_8023B8C8(o, 0x1100, 1, 0, 0);
        } else {
            F(F32, o, 0x534) = -15.0f;
            F(F32, o, 0x64) = 0.0f;
            F(F32, o, 0x6c) = 0.0f;
            F(F32, o, 0x68) = 3.0f;
            F(F32, o, 0x38) = F(F32, o, 0x38) + 0.15f;
            fn_8023B8C8(o, 0x1400, 1, 0, 0);
        }
        S32 kind = F(S32, o, 0xa4c);
        if (kind == 0) {
            fn_800B6808(o, 1);
            return;
        }
        S32 big = F(S32, o, 0xa3c);
        if (big != 0 && kind == 4) {
            fn_801C0BFC(lbl_8035C62C, (Vec3f*)(o + 0x34), 0);
            F(F32, o, 0x830) = 0.0f;
            fn_800D0A18(o, 5, o + 0xa6c, o + 0xa60);
        } else if (big != 0 && F(S32, o, 0xa44) != 0 && kind == 1) {
            fn_801C0BFC(lbl_8035C62C, (Vec3f*)(o + 0x34), 0);
            F(F32, o, 0x830) = F(F32, o, 0x830) - 1.0f;
            fn_800D0A18(o, 4, o + 0xa6c, o + 0xa60);
        } else if (big != 0 && kind == 2) {
            fn_801C0BFC(lbl_8035C640, (Vec3f*)(o + 0x34), 0);
            F(F32, o, 0x830) = F(F32, o, 0x830) - 1.0f;
            fn_800D0A18(o, 4, o + 0xa6c, o + 0xa60);
        } else {
            fn_801C0BFC(lbl_8035C640, (Vec3f*)(o + 0x34), 0);
            F(F32, o, 0x830) = F(F32, o, 0x830) - 0.34f;
            fn_800D0A18(o, 3, o + 0xa6c, o + 0xa60);
        }
        if (!OGt(F(F32, o, 0x830), 0.0f)) {
            fn_800B65C8(o, 5);
            return;
        }
        fn_800B6808(o, 1);
        Stamp(o);
        return;
    }
    case 1:
        if (F(S32, o, 0x92c) == 4) {
            F32 offs[3];
            offs[0] = 0.0f; offs[2] = 0.0f; offs[1] = 0.0f;
            offs[2] = -0.5f;
            const volatile F32* off = offs;
            char* m = o + 0x40;
            float oy = off[1], ox = off[0], oz = off[2];
            float wx = oz * F(F32, m, 0x18) + (ox * F(F32, m, 0x00) + Mulf(oy, F(F32, m, 0x0c)));
            float wy = oz * F(F32, m, 0x1c) + (ox * F(F32, m, 0x04) + Mulf(oy, F(F32, m, 0x10)));
            float wz = oz * F(F32, m, 0x20) + (ox * F(F32, m, 0x08) + Mulf(oy, F(F32, m, 0x14)));
            PORT_TEMP(Vec3f, pt)(wx + F(F32, o, 0x34), wy + F(F32, o, 0x38), wz + F(F32, o, 0x3c));
            F(F32, o, 0x534) = -9.8f;
            fn_800D31D8(o, &pt, 4.5f, 2.5f);
            if (F(S32, o, 0x894) > 0)
                fn_800D3024(o);
        }
        fn_800B6808(o, 5);
        Stamp(o);
        return;
    case 5:
        F(S32, o, 0x24c) = 0;
        fn_800B65C8(o, 2);
        return;
    default:
        return;
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=1,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x40400000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=1,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3fc00000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=1,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x92c=4,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3f800000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3fc00000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=2,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3f800000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=1,a1+0xa4c=4,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=1,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=1,a1+0x934=0,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=4,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=4,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3f800000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x92c=4,a1+0xa4c=0,a1+0xa3c=0,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=1,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x40400000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=2,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40400000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40400000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3f800000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3f800000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=1,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x40400000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=4,a1+0xa4c=4,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3f800000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=1,a1+0x934=5,a1+0x92c=1,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3f800000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3fc00000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=2,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3e4ccccd,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=3,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e4ccccd,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3f800000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3f800000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=1,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3f800000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x92c=4,a1+0xa4c=4,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3f800000,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x92c=4,a1+0xa4c=0,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40400000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=4,a1+0xa4c=1,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40400000,a1+0x894=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=2,a1+0x92c=4,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x40400000,a1+0x894=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=1,a1+0x934=0,a1+0x92c=4,a1+0xa4c=3,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e4ccccd,a1+0x894=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=1,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=1,a1+0x830=0x3fc00000,a1+0x894=1
