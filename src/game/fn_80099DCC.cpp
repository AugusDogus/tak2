#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
struct Voice {
    char pad[0xc];
    virtual void V0();
    virtual void Play(const char* name);   // slot 1
};
extern "C" {
extern const float lbl_80406F68;         // pi
extern const float lbl_80406F6C;         // 2 pi
extern U32 lbl_80405C0C, lbl_80405BD8, lbl_80405C00, lbl_80405C1C, lbl_80405BDC;   // collision group bits
extern S32 lbl_80405F88;                 // random seed
extern GP(char) lbl_80404F64;            // game globals
extern GP(char) lbl_80405060[2];         // model set names
extern char lbl_803D55F4[];              // parameter file
extern char lbl_803D5340[];              // message hub
extern char lbl_80358C2C[];              // pickup type table (0x60 bytes each)
extern F32 lbl_803A0A94[];               // bob curve (200 samples), built on first use
extern char lbl_8035A074[];              // "pickup_info"
extern char lbl_8035A080[];              // "pickup_type"
extern char lbl_8035A08C[];              // "type"
extern char lbl_8035A094[];              // "pickup_ID"
extern char lbl_80354F04[];              // "ID"
extern char lbl_8035A0A0[];              // "pickup_ID_String"
extern char lbl_8035A0B4[];              // "ID_String"
extern char lbl_8035A0C0[];              // "pickup_emitter"
extern char lbl_8035A0D0[];              // "emitter"
extern char lbl_8035A0D8[];              // "pickup_stationary"
extern char lbl_8034BB90[];              // ""
extern char lbl_8035A0EC[];              // "environ\pickups"
extern char lbl_8035A0FC[];              // "ALCMY_Animal.mdb"
extern char lbl_8035A110[];              // "ALCMY_Animal.sdb"
extern char lbl_80355214[];              // "%s.mdb"
extern char lbl_8035A124[];              // "environ\Alchemy"
int fn_801E4564(char*);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);
char* fn_801E1E58(void*, const char*, const char*);
int fn_801E1E04(char*, const char*, const char*);
void fn_8009A810(char*, char*);
int fn_8009C134(char*, char*);
// strcpy and sprintf are stubbed in the harness: the two name buffers hold whatever the frame had
void fn_8023B764(void* g, const char* a, const char* b, const char* c, int v, int z, int w);   // in a3=16 ign a3=0 a3=1 a3=2 a3=3 a3=4 a3=5 a3=6 a3=7 a3=8 a3=9 a3=10 a3=11 a3=12 a3=13 a3=14 a3=15
void fn_80190DEC(char*, const char*);    // in a1=16 ign a1=0 a1=1 a1=2 a1=3 a1=4 a1=5 a1=6 a1=7 a1=8 a1=9 a1=10 a1=11 a1=12 a1=13 a1=14 a1=15
int fn_8018E650(char*, const char*, ...);   // in a1=16 a3=16 ign a1=0 a1=1 a1=2 a1=3 a1=4 a1=5 a1=6 a1=7 a1=8 a1=9 a1=10 a1=11 a1=12 a1=13 a1=14 a1=15 a3=0 a3=1 a3=2 a3=3 a3=4 a3=5 a3=6 a3=7 a3=8 a3=9 a3=10 a3=11 a3=12 a3=13 a3=14 a3=15
void fn_8009BD6C(void*, const char*);
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_802066D8(void* o, float f);
void fn_80207D58(char*, const char*, int);
void fn_8009A874(char*, int);
void fn_80205190(void* o, float f);
void fn_802052A4(void* o, float f);
void fn_802053BC(void* o, float f);
void fn_801E4CF0(void* o, float f);
char* fn_80276090(void*, int);
void fn_802082D8(char* o, Vec3f* p, int n);
void fn_8020B538(char*, float, float);
void fn_8020B614(char*, float);
void fn_8027734C(char*, int);
float fn_8018D424(float);                // sin
void fn_8029B57C(char* p, int z);
void fn_801CA53C(char*, char*, int);
int fn_8009A760(int);
}
static inline float Fabs(float x)
{
    unsigned b = *(unsigned*)&x & 0x7fffffffu;
    return *(float*)&b;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Scale3(char* o, float kx, float ky, float kz)
{
    fn_80205190(o, Mulf(kx, F(F32, o, 0x394) + F(F32, o, 0x394)));
    fn_802052A4(o, Mulf(ky, F(F32, o, 0x398) + F(F32, o, 0x398)));
    fn_802053BC(o, Mulf(kz, F(F32, o, 0x39c) + F(F32, o, 0x39c)));
}
// Pickup init: collision groups, the "pickup_info" parameters (type, id, emitter, stationary), the type table entry
// (o+0x5dc -> lbl_80358C2C), model override for types 9 and 0x16, emitter, size with 10% jitter, model set, scale from
// the table, optional ground offset / shadow / flags, the shared bob curve, and the respawn time.
extern "C" int fn_80099DCC(char* o)
{
    char* emitter = 0;
    int stationary = 0;
    if (!fn_801E4564(o))
        return 0;
    F(U32, o, 0x134) = lbl_80405C0C;
    F(F32, o, 0x638) = 0.0f;
    F(S32, o, 0x604) = 0;
    F(S32, o, 0x608) = 0;
    F(F32, o, 0x60c) = 0.0f;
    U32 groups = lbl_80405BD8 | lbl_80405C0C | lbl_80405C00 | lbl_80405C1C;
    U32 g = F(U32, o, 0x10) | groups;
    F(U32, o, 0x10) = g;
    F(U32, o, 0x10c) = F(U32, o, 0x10c) | 0x10000u;
    U32 keep = ~lbl_80405BDC;
    F(S32, o, 0x600) = -1;
    F(U32, o, 0x10) = g & keep;
    F(S32, o, 0x5e0) = 0;
    F(S32, o, 0x5e4) = 0;
    F(S32, o, 0x4fc) = 0;
    if (F(S32, o, 0x5d4) == 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8035A074);
        char* t = fn_801E1E58(lbl_803D55F4, lbl_8035A080, lbl_8035A08C);
        if (!t)
            t = o + 0x1b8;
        fn_8009A810(o, t);
        U32 v = (U32)fn_801E1E04(lbl_803D55F4, lbl_8035A094, lbl_80354F04);
        if (v <= 0x1f)
            F(S32, o, 0x600) = 1 << v;
        t = fn_801E1E58(lbl_803D55F4, lbl_8035A0A0, lbl_8035A0B4);
        if (t)
            F(S32, o, 0x600) = fn_8009C134(o, t);
        emitter = fn_801E1E58(lbl_803D55F4, lbl_8035A0C0, lbl_8035A0D0);
        stationary = fn_801E1E04(lbl_803D55F4, lbl_8035A0D8, lbl_8034BB90) == 1;
    }
    if (F(S32, o, 0x5d8) != -1) {
        F(GP(char), o, 0x5dc) = lbl_80358C2C + F(S32, o, 0x5d8) * 0x60;
    } else {
        int i = 0;
        char* e = lbl_80358C2C;
        F(GP(char), o, 0x5dc) = 0;
        if (F(S32, e, 4) != 0) {
            S32 type = F(S32, o, 0x5d4);
            do {
                if (F(S32, e, 4) == type)
                    F(GP(char), o, 0x5dc) = e;
                e += 0x60;
                i++;
                if (F(GP(char), o, 0x5dc) != 0)
                    break;
            } while (F(S32, e, 4) != 0);
        }
        if (F(GP(char), o, 0x5dc) == 0)
            F(GP(char), o, 0x5dc) = lbl_80358C2C + i * 0x60;
    }
    {
        U32 x = F(U32, o, 0x34), y = F(U32, o, 0x38), z = F(U32, o, 0x3c);
        F(U32, o, 0x5f0) = x;
        F(U32, o, 0x5f8) = z;
        F(U32, o, 0x5f4) = y;
        x = F(U32, o, 0x34); z = F(U32, o, 0x3c); y = F(U32, o, 0x38);
        F(U32, o, 0x4c0) = x;
        F(U32, o, 0x4c8) = z;
        F(U32, o, 0x4c4) = y;
    }
    if (F(S32, o, 0x5d4) == 9) {
        fn_8023B764(o, lbl_8035A0EC, lbl_8035A0FC, lbl_8035A110, 0, 0, 0xffff);
    } else if (F(S32, o, 0x5d4) == 0x16) {
        char base[64], file[64];
        fn_80190DEC(base, o + 0x1d8);
        fn_8018E650(file, lbl_80355214, base);
        fn_8023B764(o, lbl_8035A124, file, lbl_8034BB90, 0, 0, 0xffff);
    }
    F(S32, o, 0x5ec) = 0;
    if (F(U32, F(GP(char), o, 0x5dc), 8) & 2) {
        if (emitter && F(U8, emitter, 0) != 0)
            fn_8009BD6C(o, emitter);
        else
            fn_8009BD6C(o, F(GP(char), F(GP(char), o, 0x5dc), 0xc));
    }
    float jit = Mulf(F(F32, F(GP(char), o, 0x5dc), 0x20), 0.1f);
    float rnd = fn_801CDFCC(&lbl_80405F88, -jit, jit);
    fn_802066D8(o, F(F32, F(GP(char), o, 0x5dc), 0x20) + rnd);
    fn_80207D58(o, lbl_80405060[F(S32, F(GP(char), o, 0x5dc), 0x2c)], 0);
    int mode = 0;
    if ((F(U32, F(GP(char), o, 0x5dc), 8) & 0x04000040u) != 0x40 || stationary)
        mode = 1;
    fn_8009A874(o, mode);
    char* e = F(GP(char), o, 0x5dc);
    F(F32, o, 0x590) = F(F32, e, 0x30);
    F(S32, o, 0x5fc) = 0;
    F(F32, o, 0x630) = 0.5f;
    F(F32, o, 0x634) = 0.0f;
    F(F32, o, 0x610) = 0.0f;
    S32 lvl0 = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
    if (F(S32, o, 0x5d4) == 0xa && (lvl0 == 0x10 || lvl0 == 0x12 || lvl0 == 0x13)) {
        fn_80205190(o, Mulf(F(F32, o, 0x394) + F(F32, o, 0x394), 4.0f));
        fn_802052A4(o, Mulf(F(F32, F(GP(char), o, 0x5dc), 0x44), F(F32, o, 0x398) + F(F32, o, 0x398)));
        fn_802053BC(o, Mulf(F(F32, o, 0x39c) + F(F32, o, 0x39c), 4.0f));
    } else {
        fn_80205190(o, Mulf(F(F32, e, 0x40), F(F32, o, 0x394) + F(F32, o, 0x394)));
        fn_802052A4(o, Mulf(F(F32, F(GP(char), o, 0x5dc), 0x44), F(F32, o, 0x398) + F(F32, o, 0x398)));
        fn_802053BC(o, Mulf(F(F32, F(GP(char), o, 0x5dc), 0x48), F(F32, o, 0x39c) + F(F32, o, 0x39c)));
    }
    if (F(S32, o, 0x5d4) == 0xa)
        fn_801E4CF0(o, 0.1f);
    if (F(U32, F(GP(char), o, 0x5dc), 8) & 0x1000) {
        char* box = fn_80276090(F(GP(char), o, 0x80), 0);
        PORT_TEMP(Vec3f, off)(0.0f, -F(F32, box, 0x18), 0.0f);
        fn_802082D8(o, &off, 0);
        float sx = F(F32, o, 0x2c4);
        float vx = Mulf(off.x, sx);
        float sy = F(F32, o, 0x2c8), sz = F(F32, o, 0x2cc);
        float nx = F(F32, o, 0x288) + vx;
        float vz = Mulf(off.z, sz), vy = Mulf(off.y, sy);
        float ny = F(F32, o, 0x28c) + vy, nz = F(F32, o, 0x290) + vz;
        F(F32, o, 0x288) = nx;
        F(F32, o, 0x28c) = ny;
        F(F32, o, 0x290) = nz;
        Vec3f w = F(Vec3f, o, 0x288) * F(Mtx33, o, 0x40);
        float ax = w.x + F(F32, o, 0x34), az = w.z + F(F32, o, 0x3c), ay = w.y + F(F32, o, 0x38);
        F(F32, o, 0x27c) = ax;
        F(F32, o, 0x284) = az;
        F(F32, o, 0x280) = ay;
    }
    if (F(U32, F(GP(char), o, 0x5dc), 8) & 0x4000) {
        char* t = F(GP(char), o, 0x5dc);
        fn_8020B538(o, F(F32, t, 0x34), F(F32, t, 0x38));
        fn_8020B614(o, F(F32, F(GP(char), o, 0x5dc), 0x3c));
    }
    if (F(U32, F(GP(char), o, 0x5dc), 8) & 0x10000000u) {
        char* m = F(GP(char), o, 0x80);
        F(U16, m, 2) = F(U16, m, 2) | 0x10;
    }
    if (F(U32, F(GP(char), o, 0x5dc), 8) & 0x20000000u)
        fn_8027734C(F(GP(char), o, 0x80), 1);
    F(F32, o, 0x614) = 0.0f;
    if (lbl_803A0A94[0] == -1.0f) {
        float npi = -lbl_80406F68;
        float step = Mulf(lbl_80406F6C, 0.005f);
        float mx = 0.0f;
        for (int i = 0; i <= 199; i++) {
            float x = (float)i * step + npi;
            float v = fn_8018D424(x);
            v = v + fn_8018D424(x + x);
            lbl_803A0A94[i] = v;
            float av = Fabs(v);
            if (!OLe(av, mx))
                mx = av;
        }
        for (int i = 0; i < 200; i++)
            lbl_803A0A94[i] = lbl_803A0A94[i] / mx;
    }
    if (F(U32, F(GP(char), o, 0x5dc), 8) & 0x48)
        fn_8029B57C(F(GP(char), o, 0x80), 0);
    S32 notify = F(U16, F(GP(char), o, 0x5dc), 8) & 1;
    F(S32, o, 0x604) = notify;
    if (notify != 0)
        fn_801CA53C(lbl_803D5340, o + 0x194, 0x20000);
    char* t = F(GP(char), o, 0x5dc);
    if (t != 0) {
        char* snd = F(GP(char), t, 0x14);
        if (snd != 0 && F(U8, snd, 0) != 0)
            ((Voice*)F(GP(char), o, 0xa8))->Play(snd);
    }
    S32 type = F(S32, o, 0x5d4);
    float respawn;
    S32 lvl = 0;
    int none = 0;
    if (type == 0x16 || type == 0xb) {
        lvl = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
        if (lvl == 2 || lvl == 8 || lvl == 0x15)
            none = 1;
    }
    if (none)
        respawn = 0.0f;
    else
        respawn = F(F32, lbl_80358C2C + 0x58, fn_8009A760(type) * 0x60);
    F(F32, o, 0x5d0) = respawn;
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=1 PPC_POKE=a1+0x5d4=0,a1+0x5d8=0,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=9,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=10,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=11,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0xbf800000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=3,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=10,a1+0x5d8=5,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=2,a1+0x5d8=0,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=0 PPC_POKE=a1+0x5d4=4,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=5,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=0,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=9,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=10,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=11,a1+0x5d8=1,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0xbf800000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=3,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=10,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=19,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=1 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=2,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=0 PPC_POKE=a1+0x5d4=4,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=19,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=5,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=0,a1+0x5d8=5,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=9,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=10,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=11,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=3,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=0 PPC_POKE=a1+0x5d4=10,a1+0x5d8=2,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0xbf800000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=2,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=4,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=0,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=5,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
