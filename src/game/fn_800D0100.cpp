#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const float lbl_80406F68;         // pi
extern const float lbl_80406F70;         // pi / 2
extern F32 lbl_803D527C;                 // game time
extern S32 lbl_80405F88;                 // random seed
extern char lbl_8035CD68[];              // "pelvis"
extern char lbl_8035CC90[];              // "NMEonFire"
extern char lbl_8035CE84[];                     // on-fire voice
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
void fn_801C0BD0(char*, char*, char*, float, float);
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8023B99C(char*, const char*);     // bone index
Vec3f fn_8023BE1C(char*, int, const Vec3f&);
Vec3f fn_8023BE98(void*, int);
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);
void fn_80294BF0(void*);
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Enemy "on fire" state: start the panic run (animation 0xa00, fire effect on the pelvis, 2.5f seconds), then run around
// (toward or away from the target by distance) losing 0.1 health every half second with an occasional cry, and end in
// death or recovery.
extern "C" void fn_800D0100(char* o)
{
    switch (F(S32, o, 0x934)) {
    case 0: {
        if (F(S32, o, 0x898) == 4)
            fn_800B6A34(o, 0);
        F(F32, o, 0x968) = lbl_803D527C + 2.5f;
        F(F32, o, 0x948) = lbl_803D527C + 0.25f;
        fn_8023B8C8(o, 0xa00, 0, 0, 0);
        if (F(GP(void), o, 0x8dc) != 0)
            fn_80294BF0(F(GP(void), o, 0x8dc));
        Vec3f bp = fn_8023BE98(o, fn_8023B99C(o, lbl_8035CD68));
        F(F32, o, 0x954) = bp.x;
        F(F32, o, 0x958) = bp.y;
        F(F32, o, 0x95c) = bp.z;
        F32 offs[3];
        offs[0] = 0.0f; offs[1] = 2.0f; offs[2] = 1.0f;
        const volatile F32* off = offs;
        char* m = o + 0x40;
        float ox = off[0];
        float wx = (ox * F(F32, m, 0x00) + (F(F32, m, 0x0c) + F(F32, m, 0x0c))) + F(F32, m, 0x18);
        float wy = (ox * F(F32, m, 0x04) + (F(F32, m, 0x10) + F(F32, m, 0x10))) + F(F32, m, 0x1c);
        float wz = (ox * F(F32, m, 0x08) + (F(F32, m, 0x14) + F(F32, m, 0x14))) + F(F32, m, 0x20);
        PORT_TEMP(Vec3f, dir)(wx, wy, wz);
        F(GP(void), o, 0x8dc) = fn_80293088(lbl_8035CC90, (Vec3f*)(o + 0x954), 0, &dir, 0, 0, 0, 0, -1);
        fn_800B6808(o, 1);
        break;
    }
    case 1: {
        F32 offs[3];
        offs[0] = 0.0f; offs[1] = 0.0f; offs[2] = 0.1f;
        const volatile F32* off = offs;
        char* m = o + 0x40;
        float a = Mulf(F(F32, m, 0x18), 0.1f), b = Mulf(F(F32, m, 0x1c), 0.1f), c = Mulf(F(F32, m, 0x20), 0.1f);
        float ox = off[0];
        float wy = ox * F(F32, m, 0x04) + b;
        float wx = ox * F(F32, m, 0x00) + a;
        float wz = ox * F(F32, m, 0x08) + c;
        PORT_TEMP(Vec3f, fwd)(wx, wy, wz);
        Vec3f bp = fn_8023BE1C(o, fn_8023B99C(o, lbl_8035CD68), fwd);
        F(F32, o, 0x954) = bp.x;
        F(F32, o, 0x95c) = bp.z;
        F(F32, o, 0x958) = bp.y;
        float now = lbl_803D527C;
        if (!OLe(now, F(F32, o, 0x968))) {
            fn_800B6808(o, 5);
            break;
        }
        if (!OLe(now, F(F32, o, 0x948))) {
            if (!OGe(fn_801CDFCC(&lbl_80405F88, 0.0f, 100.0f), 75.0f))
                fn_801C0BD0(lbl_8035CE84, o, 0, 1.0f, 1.0f);
            float next = lbl_803D527C + 0.5f;
            float hp = F(F32, o, 0x830) - 0.1f;
            F(F32, o, 0x830) = hp;
            F(F32, o, 0x948) = next;
            if (!OGt(hp, 0.0f))
                fn_800B6808(o, 5);
        }
        F(F32, o, 0xa2c) = 4.0f;
        F(S32, o, 0xa20) = 1;
        F(S32, o, 0xa24) = 1;
        if (!OGe(F(F32, o, 0x918), 50.0f)) {
            F(F32, o, 0xa30) = F(F32, o, 0x91c) + lbl_80406F68;
            F(S32, o, 0xa28) = 1;
            F(F32, o, 0xa34) = 0.25f;
        } else {
            F(S32, o, 0xa28) = 0;
            F(F32, o, 0xa34) = 0.5f;
            F(F32, o, 0xa30) = lbl_80406F70;
        }
        break;
    }
    case 5:
        F(S32, o, 0xa20) = 0;
        F(F32, o, 0xa34) = 0.0f;
        F(F32, o, 0xa2c) = 0.0f;
        F(S32, o, 0xa24) = 0;
        if (F(GP(void), o, 0x8dc) != 0) {
            fn_80294BF0(F(GP(void), o, 0x8dc));
            F(GP(void), o, 0x8dc) = 0;
        }
        if (!OGt(F(F32, o, 0x830), 0.0f))
            fn_800B65C8(o, 5);
        else
            fn_800B65C8(o, 2);
        break;
    default:
        break;
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=0,a1+0x898=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=4,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3d4ccccd,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x898=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x898=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3d4ccccd,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=2,a1+0x898=0,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=0,a1+0x898=4,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=0,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x898=4,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x898=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3d4ccccd,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x898=4,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=2,a1+0x898=0,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=0,a1+0x898=4,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x898=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=0,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3d4ccccd,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x898=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=2,a1+0x898=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=0,a1+0x898=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=4,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3d4ccccd,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x898=4,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x898=4,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3d4ccccd,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=2,a1+0x898=4,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x3d4ccccd,a1+0x918=0x42700000
