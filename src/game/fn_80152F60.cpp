#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#include "game/vtab.h"
struct Mode { char pad[0xc]; VS4(a) virtual int Id(); };
struct Cam { char p0[0x164]; F32 f164; };
struct CamSys { char p0[0x80]; GP(Mode) mode; int ModeId() { if (!mode) return 0; return mode->Id(); } };
struct Actor { char p0[0x10c]; U32 flags; };
struct Player {
    char p0[0x28]; GP(Actor) carrier; char p2c[8]; Vec3f pos; Mtx33 rot; Vec3f vel, acc; char p7c[0x5b48]; GP(CamSys) cams;
    void SetCarrier(Actor* m)
    {
        carrier = m;
        if (m) m->flags |= 0x10000;
    }
};
struct Rail : Actor { char p110[0x390]; Vec3f a, b; char p4b8[0x4c]; S32 f504; };
static inline Vec3f Sub(const Vec3f& a, const Vec3f& b) { return b - a; }
struct Zip {
    GP(Player) pl;
    char p4[4];
    U32 flags;
    GP(Rail) rail;
    char p10[8];
    F32 f18, f1c;
    Vec3f dir;
    F32 f2c;
    Vec3f off;
    S32 effect;
    char p40[4];
    F32 f44;
    Vec3f pos;
    char f54[4];
    char f58[4];
};
extern "C" {
extern GP(char) lbl_8040572C;
int fn_801C0BA4(const char*, Player*, void*);
void fn_80153FC4(Zip*, float);
Cam* fn_8021467C(void*, int);
int fn_80293088(const char* name, Vec3f* pos, Vec3f*, int, int, int, int, int, int);
void fn_800FE834(Cam*, float, int);
void fn_800FED0C(Cam*, int);
void fn_80154514(char*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& a) { return (a * a).Ref().Sum(); }
// the part of v along d
static inline Vec3f Project(const Vec3f& v, const Vec3f& d)
{
    return (d * Dot(d, v)).Ref() * (1.0f / LenSq(d));
}
// Camera-follow state init: reset the orbit vectors from the target's two anchor points
// (+0x4a0/+0x4ac), normalise and scale them, then spawn the effect and register on the target.
extern "C" char* fn_80152F60(Zip* p)
{
    fn_801C0BA4("zip_line", p->pl, p->f54);
    p->f18 = 0.75f;
    fn_80153FC4(p, 0.0f);
    Zero(p->pl->acc);
    p->dir = Sub(p->rail->a, p->rail->b);
    p->dir.Normalize();
    p->dir *= 5.0f;
    p->flags &= 0x7fffffff;
    p->pl->vel = Project(p->pl->vel, p->dir);
    if (p->rail->f504 < 0) {
        Zero(p->dir);
        p->f2c = 0.0f;
        p->off = Sub(p->rail->a, p->rail->b);
        p->off.Normalize();
        p->off *= 2.0f;
        Zero(p->pl->vel);
    }
    p->effect = fn_80293088("Zipline", &p->pos, 0, 0, 0, 0, 0, 0, -1);
    p->f44 = 2.0f;
    if (p->pl->cams->ModeId() == 10) {
        Cam* s = fn_8021467C(lbl_8040572C + 0x70, 10);
        p->f1c = s->f164;
        fn_800FE834(s, 1.75f, 0);
        fn_800FED0C(s, 1);
    }
    fn_80154514(p->f58);
    p->pl->SetCarrier(p->rail);
    return p->f58;
}
