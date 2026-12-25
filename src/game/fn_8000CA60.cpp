#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
int fn_802ABAD4(void*, void*, const char*);
float fn_802ABB10(void*, void*, const char*);
void fn_802AB940(void*, void*, const char*, int);
void fn_802AB988(void*, void*, const char*, float);
void fn_802AB5A4(void*, void*, float);
int fn_8023B958(void*, const char*, unsigned char*);
Vec3f fn_8023BF5C(void* actor, int node);
void fn_8000BC5C(void*);
float fn_8000BD2C(Vec3f*, Vec3f*, Vec3f*, float, float);
void fn_8000BFD8(void*, Vec3f*, Vec3f*);
}
struct Anim {
    char pad[0xc];
    virtual void Play_pad0();
    virtual void Play(const char*);
};

// Script: carry beam state machine (same script variables as fn_8000C380); the beam end moves
// from the hand to the anchor at +0x380 and back. Returns a 0/1 "close to arg0" value.
extern "C" void fn_8000CA60(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    int writeBeam = 0;
    char* self = F(char*, a, 0xc8);
    int state = fn_802ABAD4(a, b, "nCodeState");
    int drawBeam = 0;
    unsigned char hand = 0xff;
    int old = state;
    float out = 0.0f;
    Vec3f cur;
    Vec3f hp;
    if (F(int, self, 0x25c)) {
        Vec3f* c = &cur;
        cur.x = fn_802ABB10(a, b, "fTargetX");
        c->y = fn_802ABB10(a, b, "fTargetY");
        c->z = fn_802ABB10(a, b, "fTargetZ");
        fn_8023B958(self, "tongue", &hand);
        hp = fn_8023BF5C(self, hand);
        Vec3f d = cur - hp;
        fn_8018CF54((d * d).Ref().Sum());   // length computed, unused (as in the original)
    }
    switch (state) {
    case 0:
        if (!F(int, self, 0x25c)) {
            state = 1;
        } else {
            F(Anim*, self, 0xa8)->Play("tongue_whip");
            state = 2;
            fn_8000BC5C(self);
        }
        break;
    case 1: {
        Vec3f d = F(Vec3f, self, 0x34) - F(Vec3f, o, 0x34);
        if (!((d * d).Ref().Sum() <= 25.0f)) {
            if (F(int, self, 0x25c)) state = 3; else state = 4;
        } else {
            out = 0.1f;
        }
        if (F(int, self, 0x25c)) drawBeam = 1;
        break;
    }
    case 2: {
        Vec3f* anchor = &F(Vec3f, self, 0x380);
        writeBeam = 1;
        drawBeam = 1;
        Vec3f d = *anchor - hp;
        float dist = fn_8018CF54((d * d).Ref().Sum());
        if (!(fn_8000BD2C(&hp, &cur, anchor, 50.0f, dist) < dist)) state = 1;
        break;
    }
    case 3:
        writeBeam = 1;
        {
            float step = fn_8000BD2C(&hp, &cur, &cur, -50.0f, 0.1f);
            drawBeam = 1;
            if (!(step > 0.1f)) state = 4;
        }
        break;
    default:
        state = 4;
    }
    if (drawBeam) fn_8000BFD8(self, &hp, &cur);
    if (state != old) fn_802AB940(a, b, "nCodeState", state);
    if (writeBeam) {
        Vec3f* c = &cur;
        fn_802AB988(a, b, "fTargetX", cur.x);
        fn_802AB988(a, b, "fTargetY", c->y);
        fn_802AB988(a, b, "fTargetZ", c->z);
    }
    fn_802AB5A4(a, b, out);
}
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1,0x92600034=0x42c80000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=0,0x92600034=0x42c80000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=2 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1 PPC_RETF=fn_8000BD2C=0.5
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=2 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1 PPC_RETF=fn_8000BD2C=1e9
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=3 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1 PPC_RETF=fn_8000BD2C=0.5
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=3 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1 PPC_RETF=fn_8000BD2C=-1.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=7 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x925000a8=0x92520000,0x9250025c=1
