#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern char lbl_8035B758[];              // effect name
void fn_800B1910();                      // effect callback
Vec3f fn_800B1768(char*, Vec3f*);        // in a2=3 (a3 with the hidden result pointer)
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete[]
float fn_801CDFCC(S32* seed, float lo, float hi);
int fn_8028DAB4(const char* name, char* pos, char* vel, char* age, int, void (*cb)(), char* owner, float, float);
int fn_802919D8(unsigned h, float f);
float fn_80291A0C(unsigned h);
float fn_8018CF54(float);                // sqrt
void* memcpy(void*, const void*, unsigned);
void* memmove(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline float Len(float x, float y, float z) { return fn_8018CF54(Mulf(x, x) + Mulf(y, y) + Mulf(z, z)); }
// Add a streamer segment at index `idx` of the growable array at o+0x5cc (0x30-byte elements: +0 effect handle,
// +4 start, +0x10 end, +0x1c velocity, +0x28 age, +0x2c length): start at o+0x5f8, end from fn_800B1768(o+0x5ec),
// random length 0.2..0.35, velocity = start-to-end limited to the length, then spawn its effect (every other one
// with reversed phase).
// The original inserts an uninitialised stack element and then fills every field of element idx; here the inserted
// element starts zeroed.
// ppcdiff-plain: off an index outside 0..count leaves the original's unset stack element in the array
extern "C" int fn_800B1A1C(char* o, int idx)
{
    char* arr = o + 0x5cc;
    S32 at = idx;
    if (idx < 0 || idx > F(S32, arr, 4))
        at = F(S32, arr, 4);
    S32 count = F(S32, arr, 4);
    int ok = 1;
    if (count == F(S32, arr, 8)) {
        S32 oldBytes = count * 0x30;
        S32 newBytes = (count + F(S32, arr, 0xc)) * 0x30;
        char* p = (char*)fn_801BB95C(newBytes);
        if (p == 0) {
            ok = 0;
        } else {
            if (F(GP(char), arr, 0) != 0) {
                memcpy(p, F(GP(char), arr, 0), oldBytes);
                if (F(GP(char), arr, 0) != 0)
                    fn_801BB9E0(F(GP(char), arr, 0));
            }
            S32 cap = F(S32, arr, 8) + F(S32, arr, 0xc);
            S32 zero = F(S32, arr, 0x10);
            F(GP(char), arr, 0) = p;
            F(S32, arr, 8) = cap;
            if (zero != 0)
                memset(p + oldBytes, 0, newBytes - oldBytes);
        }
    }
    if (ok) {
        char* e = F(GP(char), arr, 0) + at * 0x30;
        S32 tail = F(S32, arr, 4) - at;
        if (tail != 0)
            memmove(e + 0x30, e, tail * 0x30);
        for (int i = 0; i < 12; i++)
            F(U32, e, i * 4) = 0;
        F(S32, arr, 4) = F(S32, arr, 4) + 1;
    }
    S32 off = idx * 0x30;
    char* el = F(GP(char), o, 0x5cc) + off;
    {
        U32 x = F(U32, o, 0x5f8), z = F(U32, o, 0x600), y = F(U32, o, 0x5fc);
        F(U32, el, 0x4) = x;
        F(U32, el, 0xc) = z;
        F(U32, el, 0x8) = y;
    }
    PORT_TEMP(Vec3f, a)(F(F32, o, 0x5ec), F(F32, o, 0x5f0), F(F32, o, 0x5f4));
    el = F(GP(char), o, 0x5cc) + off;
    Vec3f end = fn_800B1768(o, &a);
    F(F32, el, 0x10) = end.x;
    F(F32, el, 0x18) = end.z;
    F(F32, el, 0x14) = end.y;
    el = F(GP(char), o, 0x5cc) + off;
    F(F32, el, 0x2c) = fn_801CDFCC(&lbl_80405F88, 0.2f, 0.35f);
    el = F(GP(char), o, 0x5cc) + off;
    float dz = F(F32, el, 0x18) - F(F32, el, 0xc), dx = F(F32, el, 0x10) - F(F32, el, 0x4), dy = F(F32, el, 0x14) - F(F32, el, 0x8);
    float len = Len(dx, dy, dz);
    el = F(GP(char), o, 0x5cc) + off;
    if (!OLe(len, F(F32, el, 0x2c))) {
        float inv = 1.0f / Len(dx, dy, dz);
        float nx = Mulf(dx, inv), nz = Mulf(dz, inv), ny = Mulf(dy, inv);
        float k = F(F32, F(GP(char), o, 0x5cc) + off, 0x2c);
        float vx = Mulf(nx, k), vy = Mulf(ny, k), vz = Mulf(nz, k);
        F(F32, el, 0x1c) = vx;
        F(F32, el, 0x24) = vz;
        F(F32, el, 0x20) = vy;
    } else {
        F(F32, el, 0x1c) = dx;
        F(F32, el, 0x24) = dz;
        F(F32, el, 0x20) = dy;
    }
    F(F32, F(GP(char), o, 0x5cc) + off, 0x28) = 0.0f;
    char* base = F(GP(char), o, 0x5cc);
    el = base + off;
    F(S32, base, off) = fn_8028DAB4(lbl_8035B758, el + 0x4, el + 0x1c, el + 0x28, 0, fn_800B1910, o, 1.0f, 1.0f);
    if (!(idx & 1)) {
        float ph = fn_80291A0C(F(U32, F(GP(char), o, 0x5cc), off));
        fn_802919D8(F(U32, F(GP(char), o, 0x5cc), off), -ph);
    }
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=3,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=3,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=3,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=4 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=4,a1+0x5d4=6,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=4,a1+0x5d4=6,a1+0x5d8=4,a1+0x5dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=3,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=5,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=0,a1+0x5d4=2,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=3,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=5,a1+0x5d8=4,a1+0x5dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=0,a1+0x5d4=0,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=0,a1+0x5d4=2,a1+0x5d8=4,a1+0x5dc=1
