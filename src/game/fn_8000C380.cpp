#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802ABAD4=1,fn_802AB650=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802ABAD4=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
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
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];
char* fn_802AB650(void*, void*);
int fn_802ABAD4(void*, void*, const char*);         // script variable (int)
float fn_802ABB10(void*, void*, const char*);       // script variable (float)
void fn_802AB940(void*, void*, const char*, int);
void fn_802AB988(void*, void*, const char*, float);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
int fn_8023B958(void*, const char*, unsigned char*);   // out a3=1
Vec3f fn_8023BF5C(void* actor, int node);
void fn_801CA6EC(void*, int, int, void*, void*);
void fn_8000BC5C(void*);
float fn_8000BD2C(Vec3f*, Vec3f*, Vec3f*, float, float);
void fn_8000BFD8(void*, Vec3f*, Vec3f*);
}
struct Anim {
    char pad[0xc];
    virtual void Play_pad0();
    virtual void Play(const char*);
};
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline int Is(char* o, int k) { return F(int, o, 0x1fc) == k; }
static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }

// Script: grab beam state machine (states 0..4 in script variable lbl_80345AA0, beam end in
// variables bx/by/bz). Beam goes from the caller's hand node towards object arg0 and back.
// Returns a 0..1 strength (when out of reach) and whether the grab is ready.
extern "C" void fn_8000C380(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f* target = 0;              // never read, as in the original
    if (o) target = &Pos(o);
    int state = fn_802ABAD4(a, b, "nCodeState");
    int old = state;
    float dist = 3.39e38f;
    unsigned char hand = 0xff;
    if (o) {
        fn_8023B958(self, "tongue", &hand);
        Vec3f d = Pos(o) - fn_8023BF5C(self, hand);
        dist = d.Length();
    }
    Vec3f cur;
    Vec3f hp;
    float strength = 0.0f;
    int ready = 0;
    int writeBeam = 0;
    int drawBeam = 0;
    if (state == 2 || state == 3) {
        cur.x = fn_802ABB10(a, b, "fTargetX");
        cur.y = fn_802ABB10(a, b, "fTargetY");
        cur.z = fn_802ABB10(a, b, "fTargetZ");
        if (hand == 0xff) fn_8023B958(self, "tongue", &hand);
        hp = fn_8023BF5C(self, hand);
    }
    switch (state) {
    case 0:
        state = 1;
    case 1:
        if (o && (Is(o, 0x18) || Is(o, 0x17) || Is(o, 0x98))) dist = Min(dist, 4.0f);
        if (!(dist >= 50.0)) {
            if (!(dist > 4.0f)) {
                // in reach: start the beam
                F(Anim*, self, 0xa8)->Play("tongue_whip");
                state = 2;
                if (F(int, o, 0x1fc) == 0x1d) fn_801CA6EC(lbl_803D5340, 0x80155, 0, self, 0);
                hp = fn_8023BF5C(self, hand);
                Vec3f d = Pos(o) - cur;
                d.Normalize();
                d *= 0.1f;
                cur = hp + d;
                writeBeam = 1;
                fn_8000BC5C(self);
                if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x800000)) ready = 1;
            } else if (!(dist >= 15.0f)) {
                if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x800000)) ready = 1;
            } else {
                strength = (dist - 15.0f) * 2.0f / 35.0f;
                strength = Max(strength, 0.0f);
            }
        } else {
            state = 4;
        }
        break;
    case 2: {
        Vec3f* h = &hp;
        Vec3f* c = &cur;
        Vec3f* to = o ? &Pos(o) : c;
        float step = fn_8000BD2C(h, c, to, 50.0f, Min(dist, 4.0f));
        writeBeam = 1;
        drawBeam = 1;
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
        {
            float step = fn_8000BD2C(&hp, &cur, &cur, -25.0f, 0.1f);
            drawBeam = 1;
            if (!(step > 0.1f)) {
                F(Anim*, self, 0xa8)->Play("frog_gulp");
                state = 4;
            }
        }
        break;
    default:
        state = 4;
    }
    if (drawBeam) fn_8000BFD8(self, &hp, &cur);
    if (state != old) fn_802AB940(a, b, "nCodeState", state);
    if (writeBeam) {
        fn_802AB988(a, b, "fTargetX", cur.x);
        fn_802AB988(a, b, "fTargetY", cur.y);
        fn_802AB988(a, b, "fTargetZ", cur.z);
    }
    if (state == 4) ready = 0;
    fn_802AB5A4(a, b, strength);
    fn_802AB564(a, b, ready);
}
