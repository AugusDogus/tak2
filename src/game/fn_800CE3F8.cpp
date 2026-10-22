#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const float lbl_80406F68;         // pi
extern const float lbl_80406F70;         // pi / 2
extern F32 lbl_803D527C;                 // game time
extern S32 lbl_80405F88;                 // random seed
extern char lbl_8034B96C[];              // bone name
extern char lbl_8035CC90[];              // "NMEonFire"
extern char lbl_8035CCDC[];              // on-fire voice
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_801C0BD0(char*, char*, char*, float, float);
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8023B99C(char*, const char*);     // bone index
Vec3f fn_8023BE98(void*, int);
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);
void fn_80294BF0(void*);
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Enemy "on fire" state, variant of fn_800D0100 for an enemy whose fire sits on a bone plus a body-space offset
// (0, 0.75, 0.1): 5 seconds of panic run at speed 3, losing 0.05 health every quarter second.
extern "C" void fn_800CE3F8(char* o)
{
    switch (F(S32, o, 0x934)) {
    case 0: {
        F(F32, o, 0x968) = lbl_803D527C + 5.0f;
        F(F32, o, 0x948) = lbl_803D527C + 0.25f;
        fn_8023B8C8(o, 0x1300, 0, 0, 0);
        if (F(GP(void), o, 0x8dc) != 0)
            fn_80294BF0(F(GP(void), o, 0x8dc));
        Vec3f bp = fn_8023BE98(o, fn_8023B99C(o, lbl_8034B96C));
        F(F32, o, 0x954) = bp.x;
        F(F32, o, 0x958) = bp.y + 1.0f;
        F(F32, o, 0x95c) = bp.z;
        PORT_TEMP(Vec3f, dir)(0.0f, 2.0f, 0.0f);
        F(GP(void), o, 0x8dc) = fn_80293088(lbl_8035CC90, (Vec3f*)(o + 0x954), 0, &dir, 0, 0, 0, 0, -1);
        fn_800B6808(o, 1);
        break;
    }
    case 1: {
        F32 offs[3];
        offs[0] = 0.0f; offs[1] = 0.75f; offs[2] = 0.1f;
        const volatile F32* off = offs;
        char* m = o + 0x40;
        float a = Mulf(F(F32, m, 0x0c), 0.75f), b = Mulf(F(F32, m, 0x10), 0.75f), c = Mulf(F(F32, m, 0x14), 0.75f);
        float ox = off[0];
        volatile float ix = ox * F(F32, m, 0x00) + a;
        volatile float iy = ox * F(F32, m, 0x04) + b;
        volatile float iz = ox * F(F32, m, 0x08) + c;
        float wx = F(F32, m, 0x18) * 0.1f + ix;
        float wz = F(F32, m, 0x20) * 0.1f + iz;
        float wy = F(F32, m, 0x1c) * 0.1f + iy;
        Vec3f bp = fn_8023BE98(o, fn_8023B99C(o, lbl_8034B96C));
        F(F32, o, 0x954) = bp.x + wx;
        F(F32, o, 0x95c) = bp.z + wz;
        F(F32, o, 0x958) = bp.y + wy;
        float now = lbl_803D527C;
        if (!OLe(now, F(F32, o, 0x968))) {
            fn_800B6808(o, 5);
            break;
        }
        if (!OLe(now, F(F32, o, 0x948))) {
            if (!OGe(fn_801CDFCC(&lbl_80405F88, 0.0f, 100.0f), 75.0f))
                fn_801C0BD0(lbl_8035CCDC, o, 0, 1.0f, 1.0f);
            float next = lbl_803D527C + 0.25f;
            float hp = F(F32, o, 0x830) - 0.05f;
            F(F32, o, 0x948) = next;
            F(F32, o, 0x830) = hp;
            if (!OGt(hp, 0.0f))
                fn_800B6808(o, 5);
        }
        F(F32, o, 0xa2c) = 3.0f;
        F(S32, o, 0xa20) = 1;
        F(S32, o, 0xa24) = 1;
        if (!OGe(F(F32, o, 0x918), 50.0f)) {
            F(F32, o, 0xa30) = F(F32, o, 0x91c) + lbl_80406F68;
            F(S32, o, 0xa28) = 1;
            F(F32, o, 0xa34) = 0.5f;
        } else {
            F(S32, o, 0xa28) = 0;
            F(F32, o, 0xa34) = 0.6f;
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
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41300000,a1+0x830=0x3cf5c28f,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3cf5c28f,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=5,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=2,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=0,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=2,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x3cf5c28f,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x3cf5c28f,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41100000,a1+0x830=0x3cf5c28f,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=2,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x42700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=0,a1+0x8dc=0x92600000,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3f800000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41100000,a1+0x948=0x41100000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=5,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x00000000,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=90.0 PPC_POKE=a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3cf5c28f,a1+0x918=0x41f00000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RETF=fn_801CDFCC=10.0 PPC_POKE=a1+0x934=2,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x968=0x41300000,a1+0x948=0x41300000,a1+0x830=0x3cf5c28f,a1+0x918=0x41f00000
