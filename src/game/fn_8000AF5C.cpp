#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0,0x9260015c=0x92620000,0x92620000=0,0x92620004=0,0x92620008=0,0x925001f8=5 PPC_AFTER=fn_8023BE98:a1+0=0;fn_8023BE98:a1+4=0;fn_8023BE98:a1+8=0 PPC_RETF=fn_802AB6B8=1000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0x40,0x925001f8=0xffffffff PPC_RETF=fn_802AB6B8=1000 PPC_AFTER=fn_8023BE98:a1+4=0;fn_802DD678:a3+4=0x41200000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=0,fn_802FC184=2 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0x40,0x925001f8=0xffffffff PPC_RETF=fn_802AB6B8=1000 PPC_AFTER=fn_8023BE98:a1+4=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=0,fn_802FC184=0xffffffff PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0x40,0x925001f8=0xffffffff PPC_RETF=fn_802AB6B8=-1000 PPC_AFTER=fn_8023BE98:a1+4=0;fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0x140,0x925001f8=0xffffffff PPC_RETF=fn_802AB6B8=-1000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000;fn_8023BE98:a1+4=0x41200000 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0x140,0x925001f8=0xffffffff PPC_RETF=fn_802AB6B8=-1000 PPC_AFTER=fn_8021D378:a2+0x14=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92500064=0,0x92500068=0xbf800000,0x9250006c=0x3f800000,0x92510104=0x40,0x92500068=0x3f800000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/rayquery.h"
extern "C" {
extern const F32 lbl_80406F68;
extern char lbl_80345A08[], lbl_80345A28[];
extern char lbl_803D5340[];
extern void* const lbl_80405948;
extern void* const lbl_804060DC;
extern char* const lbl_80404F64;
extern Vec3f lbl_803D613C;              // landing velocity
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
float fn_8018C24C(float, float);
void fn_80205680(void*, float);
void fn_80205600(void*, float);
void fn_8023B958(void*, const char*, unsigned char*);
Vec3f fn_8023BE98(void* actor, int node);
void fn_801CA81C(void*, int, int, void*, void*);
void fn_8020B34C(void*);
void fn_8020B4F8(void*);
void fn_802057D4(void*, float, float, float);
struct Segment;
int fn_802DD678(void*, Segment*, Vec3f*, int);   // in a2=6f
int fn_802FC184(void*, Segment*, Vec3f*, int);   // in a2=6f
void fn_80088880(void*, int, Vec3f*);
}
struct Segment { Vec3f a, b; };
struct Anim {
    char pad[0xc];
    virtual void Play_pad0();
    virtual void Play(const char*);
};

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Script, per frame during a leap at target arg0 (arg1 = height below which to probe for an
// early impact). Returns 0 while flying, 2 on an early impact, 3 on landing.
extern "C" void fn_8000AF5C(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    float probeBelow = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f& vel = F(Vec3f, self, 0x64);
    fn_80205680(self, Atan2(vel.x, vel.z));
    fn_80205600(self, -Atan2(vel.y, fn_8018CF54(vel.x * vel.x + vel.z * vel.z)));

    if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x40)) {
        // reached the target: tell it, and play the grab animation once
        unsigned char node;
        fn_8023B958(self, lbl_80345A08, &node);
        Vec3f np = fn_8023BE98(self, node);
        Vec3f* t = F(Vec3f*, o, 0x15c);
        Vec3f tp(t->x, t->y, t->z);
        Vec3f d = np - tp;
        if ((d * d).Ref().Sum() < 1.0f) {
            fn_801CA81C(lbl_803D5340, 0x300ad, 0, self, o);
            F(unsigned, F(char*, self, 0x80), 0x104) |= 0x40;
            F(Anim*, self, 0xa8)->Play(lbl_80345A28);
        }
    }
    if (vel.y < 0.0f && F(int, self, 0x1f8) != -1) {
        F(int, self, 0x1f8) = -1;
        fn_8020B34C(self);
    }
    int result = 0;
    F(float, self, 0x4e0) = vel.x;
    F(float, self, 0x4e8) = vel.z;
    if (vel.y < 0.0f) {
        unsigned char node;
        fn_8023B958(self, lbl_80345A08, &node);
        Vec3f np = fn_8023BE98(self, node);
        int cast = 1;
        if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x100)) {
            if (np.y < probeBelow) {
                Segment s;
                Vec3f hit;
                s.a = np;
                s.a.y = np.y + 5.0f;
                s.b = np;
                if (fn_802DD678(lbl_80405948, &s, &hit, 0) || fn_802FC184(lbl_804060DC, &s, &hit, 0) != -1) {
                    F(unsigned, F(char*, self, 0x80), 0x104) ^= 0x80;
                    result = 2;
                    Vec3f p = F(Vec3f, self, 0x34);
                    p.y = hit.y;
                    fn_80088880(F(void*, lbl_80404F64, 0x38fc), 0, &p);
                }
            }
            cast = F(unsigned, F(char*, self, 0x80), 0x104) & 0x100;
        }
        if (cast) {
            // landing check: ground just below the node
            RayQuery rq;
            RayQueryInit(&rq, Vec3f(np.x, np.y + 0.25f, np.z), -1.0f, 0.0f);
            if (RayQueryCast(&rq) && !(np.y - RayQueryHit(&rq).y >= 0.25f)) {
                result = 3;
                vel = lbl_803D613C;
                fn_8020B4F8(self);
                fn_802057D4(self, 0.0f, 0.1f, 0.0f);
            }
            fn_80004020(&rq, 2);
        }
    }
    if (result) F(int, self, 0x538) = 0;
    fn_802AB564(a, b, result);
}
