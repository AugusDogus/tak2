#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Pair { S32 a, b; };
extern "C" {
extern TypeId lbl_803C5D5C[];            // player type
extern S32 lbl_8040706C;
extern GP(char) lbl_80405778;
extern char lbl_803D5340[];
char* fn_800781D0(void*, Pair*, char*, char*, char*, char*, Vec3f*);
int fn_8026F790(char*);
void fn_802AF19C(int, char*, int);
int fn_801B6534(char*, Vec3f*, Vec3f*, Vec3f*, int, int, float);
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
void fn_800842E0(char*, Mtx33*, Vec3f*, Vec3f*, Vec3f*);
void fn_80253E3C(char*, char*);
void fn_8011BDD8(char*, int);
void fn_8009A874(char*, int);
void fn_8008462C(char*, char*, float);
void fn_8028D774(char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
char* fn_80293088(char*, char*, char*, int, int, int, int, int, int);
void fn_801CA6EC(char*, int, char*, char*, int);
void fn_801CA81C(char*, int, char*, char*, char*);
}
struct Proj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void Attach(int); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27(); virtual void w28(); virtual void w29(); virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36(); virtual void w37(); virtual void w38(); virtual void w39(); virtual void w40(); virtual void w41(); virtual void w42(); virtual void w43(); virtual void w44(); virtual void w45(); virtual void w46(); virtual void w47(); virtual void w48(); virtual void StartTrail(char* name); };
struct Sphere { S32 pad; Vec3f c; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(char* owner); };
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline Vec3f Xform(const Vec3f& v, const F32* m) {
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }

static inline void Bounds(char* o) {
    if (F(unsigned char, o, 0x1) & 0x20) {
        F(Bounder*, o, 0x78)->Update(o);
    } else {
        Sphere* s;
        float k = 0.0f;
        if (!(F(unsigned short, o, 0x2) & 4)) {
            s = F(Sphere*, o, 0x78);
        } else {
            char* l = F(char*, o, 0x78);
            if (!(k >= F(float, l, 0x8))) s = F(Sphere*, l, 0x0);
            else if (!(k >= F(float, l, 0xc))) s = F(Sphere*, l, 0x4);
            else s = F(Sphere*, l, 0x8);
        }
        if (s) {
            F(Vec3f, o, 0x50) = Xform(s->c, &F(float, o, 0x10));
            F(Vec3f, o, 0x60) = Sub(F(Vec3f, o, 0x50), F(float, o, 0x5c));
            F(Vec3f, o, 0x6c) = Add(F(Vec3f, o, 0x50), F(float, o, 0x5c));
        }
    }
}

// Spawn the projectile of weapon definition d (+0x4 type) for weapon w / owner o at start with
// velocity v: aim it at tgt when given (ballistic solve fn_801B6534, gravity -9.8 for type 0x35
// fired by a player, else d->3c), orient it (fixed angles d->14 when flag 0x1000, else the given
// matrix), register it, hand a held item over (player +0x64d8), update its model bounds, then
// attach trail/effect/sound/emitter from d (+0xac/+0xb0/+0xa4/+0x98) and send the fire messages.
// Returns the projectile (the tail also runs when creation failed, as in the original).
extern "C" char* fn_80080810(char* d, Mtx33* rot, Vec3f* start, Vec3f* v, Vec3f* z, char* o, char* w,
                             Vec3f* tgt, int extra)
{
    Pair p;
    p.a = F(int, d, 4);
    p.b = 0;
    F(int, d, 0xd8) = F(int, d, 0x40);
    char* pr = fn_800781D0(::operator new(0x478), &p, d + 0x70, d + 0x78, w, o, start);
    if (pr) {
        Vec3f vel = *v;
        if (F(int, F(char*, d, 0xdc), 0x3c))
            fn_802AF19C(fn_8026F790(F(char*, pr, 0x80)), pr + 0x468, F(int, F(char*, d, 0xdc), 0x3c));
        else
            F(unsigned char, pr, 0x468) = 0xff;
        F(int, pr, 0x128) = lbl_8040706C;
        Vec3f s;
        if (tgt) {
            s = *start;
            int ok;
            if (F(int, d, 0) == 0x35 && IsType(o, lbl_803C5D5C))
                ok = fn_801B6534(pr + 0x378, &s, tgt, &vel, extra, 0, -9.8f);
            else
                ok = fn_801B6534(pr + 0x378, &s, tgt, &vel, extra, 0, F(float, d, 0x3c));
            if (!ok) vel = *v;
        }
        Mtx33 m;
        if (F(unsigned, d, 0x40) & 0x1000) {
            F32* ang = (F32*)(d + 0x14);
            float a0 = ang[0];
            float s0 = fn_8018D424(a0), c0 = fn_8018D25C(a0);
            float a1 = ang[1];
            float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
            float a2 = ang[2];
            float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
            m.m[0] = c1 * c2;
            m.m[1] = s2;
            m.m[2] = -s1 * c2;
            m.m[3] = -c0 * c1 * s2 + s0 * s1;
            m.m[4] = c0 * c2;
            m.m[5] = c0 * s1 * s2 + s0 * c1;
            m.m[6] = s0 * c1 * s2 + c0 * s1;
            m.m[7] = -s0 * c2;
            m.m[8] = -s0 * s1 * s2 + c0 * c1;
        } else {
            m.m[0] = rot->m[0]; m.m[1] = rot->m[1]; m.m[2] = rot->m[2];
            m.m[3] = rot->m[3]; m.m[4] = rot->m[4]; m.m[5] = rot->m[5];
            m.m[6] = rot->m[6]; m.m[7] = rot->m[7]; m.m[8] = rot->m[8];
        }
        fn_800842E0(pr, &m, start, &vel, z);
        fn_80253E3C(lbl_80405778, pr);
        F(int, pr, 0x88) = 1;
        if (IsType(o, lbl_803C5D5C)) {
            char* held = F(char*, o, 0x64d8);
            if (held) {
                F(char*, pr, 0x3c4) = held;
                fn_8011BDD8(F(char*, o, 0x5bf8), 0);
                ((Proj*)F(char*, pr, 0x3c4))->Attach(1);
                fn_8009A874(F(char*, pr, 0x3c4), 1);
            } else {
                char* st = F(char*, o, 0x5bf8);
                if (F(unsigned, F(char*, st, 0x1a4), F(int, st, 0x1b0) * 0xd0) & 0x8000) fn_8011BDD8(st, 0);
            }
        }
        Bounds(F(char*, pr, 0x80));
    }
    if (F(char*, d, 0xac)) fn_8008462C(pr, F(char*, d, 0xac), 0.75f);
    if (F(char*, d, 0xb0) && *F(char*, d, 0xb0)) ((Proj*)pr)->StartTrail(F(char*, d, 0xb0));   // the name goes in r4 too
    if (F(char*, d, 0xa4) && *F(char*, d, 0xa4))
        fn_8028D774(F(char*, d, 0xa4), start, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (F(char*, d, 0x98) && *F(char*, d, 0x98) && !F(char*, pr, 0x370))
        F(char*, pr, 0x370) = fn_80293088(F(char*, d, 0x98), pr + 0x34, pr + 0x64, 0, 0, 0, 0, 0, -1);
    if (IsType(o, lbl_803C5D5C)) fn_801CA6EC(lbl_803D5340, 0x20029, pr, o, 0);
    if (F(char*, pr, 0x3c4)) fn_801CA81C(lbl_803D5340, 0x20073, pr, o, F(char*, pr, 0x3c4));
    return pr;
}
