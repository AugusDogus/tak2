#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802ABAD4=1,fn_802AB650=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80345B08[];
#define VEC_ONE lbl_80345B08[0]
#include "math/vec.h"
extern "C" {
extern char lbl_80345AA0[], lbl_80345AAC[], lbl_80345AB4[], lbl_80345AC0[], lbl_80345ACC[];
extern char lbl_80345AD8[], lbl_80345AE4[];
extern char lbl_803D5340[];
extern float lbl_80345AF0[], lbl_80345AF4[], lbl_80345AF8[], lbl_80345B0C[], lbl_80345B10[];
extern float lbl_80345B14[], lbl_80345B18[], lbl_80345B28[];
char* fn_802AB650(void*, void*);
int fn_802ABAD4(void*, void*, const char*);         // script variable (int)
float fn_802ABB10(void*, void*, const char*);       // script variable (float)
void fn_802AB940(void*, void*, const char*, int);
void fn_802AB988(void*, void*, const char*, float);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_8023B958(void*, const char*, unsigned char*);   // out a3=1
Vec3f fn_8023BF5C(void* actor, int node);
void fn_801CA6EC(void*, int, int, void*, void*);
void fn_8000BC5C(void*);
float fn_8000BD2C(Vec3f*, Vec3f*, float, float, Vec3f*);
void fn_8000BFD8(void*, Vec3f*, Vec3f*);
}
struct Anim {
    char pad[0xc];
    virtual void Play_pad0();
    virtual void Play(const char*);
};

// Script: grab beam state machine (states 0..4 in script variable lbl_80345AA0, beam end in
// variables bx/by/bz). Beam goes from the caller's hand node towards object arg0 and back.
// Returns a 0..1 strength (when out of reach) and whether the grab is ready.
extern "C" void fn_8000C380(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    int state = fn_802ABAD4(a, b, lbl_80345AA0);
    int old = state;
    float dist = lbl_80345AF0[0];
    unsigned char hand = 0xff;
    Vec3f cur;
    Vec3f hp;
    if (o) {
        fn_8023B958(self, lbl_80345AAC, &hand);
        hp = fn_8023BF5C(self, hand);
        cur = F(Vec3f, o, 0x34) - hp;
        dist = fn_8018CF54((cur * cur).Ref().Sum());
    }
    float strength = lbl_80345AF4[0];
    int ready = 0, writeBeam = 0, drawBeam = 0;
    if ((unsigned)(state - 2) <= 1) {
        cur.x = fn_802ABB10(a, b, lbl_80345AB4);
        cur.y = fn_802ABB10(a, b, lbl_80345AC0);
        cur.z = fn_802ABB10(a, b, lbl_80345ACC);
        if (hand == 0xff) fn_8023B958(self, lbl_80345AAC, &hand);
        hp = fn_8023BF5C(self, hand);
    }
    switch (state) {
    case 0:
        state = 1;
    case 1:
        if (o && (F(int, o, 0x1fc) == 0x18 || F(int, o, 0x1fc) == 0x17 || F(int, o, 0x1fc) == 0x98)) {
            float r = lbl_80345AF8[0];
            if (dist < r) r = dist;
            dist = r;
        }
        if (!(dist < 50.0)) goto out;
        if (!(dist > lbl_80345AF8[0])) {
            // in reach: start the beam
            F(Anim*, self, 0xa8)->Play(lbl_80345AD8);
            state = 2;
            if (F(int, o, 0x1fc) == 0x1d) fn_801CA6EC(lbl_803D5340, 0x80155, 0, self, 0);
            hp = fn_8023BF5C(self, hand);
            Vec3f d = F(Vec3f, o, 0x34) - cur;
            d.Normalize();
            d *= lbl_80345B0C[0];
            cur = hp + d;
            writeBeam = 1;
            fn_8000BC5C(self);
        } else if (dist >= lbl_80345B10[0]) {
            float s = (dist - lbl_80345B10[0] + (dist - lbl_80345B10[0])) * lbl_80345B14[0];
            float r = lbl_80345AF4[0];
            if (s > r) r = s;
            strength = r;
            break;
        }
        if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x800000)) ready = 1;
        break;
    case 2: {
        Vec3f* to = o ? &F(Vec3f, o, 0x34) : &cur;
        float lim = lbl_80345AF8[0];
        if (dist < lim) lim = dist;
        writeBeam = 1;
        drawBeam = 1;
        float step = fn_8000BD2C(&hp, &cur, lbl_80345B18[0], lim, to);
        if (!(step < dist)) {
            if (F(int, o, 0x1fc) == 0x1d) fn_801CA6EC(lbl_803D5340, 0x100bd, 0, self, 0);
            else fn_801CA6EC(lbl_803D5340, 0x2000d, 0, self, o ? o + 0x194 : 0);
            state = 3;
        } else if (!(step < 4.0)) {
            state = 3;
        }
        break;
    }
    case 3:
        writeBeam = 1;
        if (!(fn_8000BD2C(&hp, &cur, lbl_80345B28[0], lbl_80345B0C[0], &cur) > lbl_80345B0C[0])) {
            F(Anim*, self, 0xa8)->Play(lbl_80345AE4);
            state = 4;
        }
        drawBeam = 1;
        break;
    default:
    out:
        state = 4;
    }
    if (drawBeam) fn_8000BFD8(self, &hp, &cur);
    if (state != old) fn_802AB940(a, b, lbl_80345AA0, state);
    if (writeBeam) {
        fn_802AB988(a, b, lbl_80345AB4, cur.x);
        fn_802AB988(a, b, lbl_80345AC0, cur.y);
        fn_802AB988(a, b, lbl_80345ACC, cur.z);
    }
    if (state == 4) ready = 0;
    fn_802AB5A4(a, b, strength);
    fn_802AB564(a, b, ready);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x18 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x40000000,0x926001fc=0x1d PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x40000000,0x926001fc=0x16 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x16 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x98,0x92510104=0x800000 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41a00000,0x926001fc=0x16 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x42700000,0x926001fc=0x17 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x1d PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=2 PPC_RETF=fn_8000BD2C=20.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x16 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=2 PPC_RETF=fn_8000BD2C=20.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x16 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=2 PPC_RETF=fn_8000BD2C=1.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000,0x926001fc=0x16 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=2 PPC_RETF=fn_8000BD2C=5.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0,fn_802ABAD4=2 PPC_RETF=fn_8000BD2C=5.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=3 PPC_RETF=fn_8000BD2C=0.05
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=3 PPC_RETF=fn_8000BD2C=1.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=7
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x925000a8=0x92520000,0x92500080=0x92510000,0x92510104=0,0x92600038=0,0x9260003c=0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_VRET=0 PPC_RET=fn_802AB650=0,fn_802ABAD4=1
