#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M4 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetTranslation(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
struct Slot { char pad[0xc]; S32 active; };
struct Skel { char pad[0xc]; S32 frame; };
struct Render : Inst {
    char pad7c[0x94 - 0x7c];
    GP(Skel) skel;
    char pad98[0xf0 - 0x98];
    GP(Slot) slots[3];
    char padfc[0x174 - 0xfc];
    GP(void) anim;
};
struct Actor {
    char pad[0x80];
    GP(Render) inst;
    char pad84[0x94 - 0x84];
    S32 visible;
    S32 f98;
    S32 dirty;
    GP(void) tree;
    GP(void) extra;
};
struct Clock { U32 ms; char pad[0xc]; F32 dt; };
extern "C" {
extern Clock lbl_803D5268;
extern S32 lbl_803D6A94[];
void Profiler_Start(int);
void Profiler_Stop(int);
void BoneChainSet__SetTimeScale(void*, float);
int WindMgr__CollectActive(int, int);
void fn_80289F10(int, int);
void ts_Advance(Render*, int, U16);
int fn_802B0D6C(void*, int, int);
void fn_8023CE74(Actor*, float);
}
static inline float FrameTime() { return (float)lbl_803D5268.ms * 0.001f; }
static inline int IsSet(int v) { int r = 1; if (v == 0) r = 0; return r; }
static inline void Step(void* a, int t, int f, int same) { fn_802B0D6C(a, t, IsSet(f) | IsSet(same)); }
// Advances the animation of an actor by one frame (300 ticks per second) and refreshes its bounds.
extern "C" void fn_8023CA50(Actor* o, int force, int fixed)
{
    short ticks;
    if (fixed) ticks = (int)(FrameTime() * 300.0f + 0.5f);
    else ticks = (int)(lbl_803D5268.dt * 300.0f + 0.5f);
    Profiler_Start(0x1c);
    if (o->dirty) {
        o->dirty = 0;
        force = 1;
    }
    if (!o->visible && !force) return;
    if (o->tree) BoneChainSet__SetTimeScale(o->tree, (float)ticks * (1.0f / 300.0f));
    if (o->tree || o->extra) {
        if (WindMgr__CollectActive(0, 0x10)) fn_80289F10(0, 0);
    }
    Profiler_Stop(0x1c);
    Profiler_Start(0x1d);
    for (int i = 0; i <= 2; i++) {
        if (o->inst->slots[i] && o->inst->slots[i]->active) ts_Advance(o->inst, i, ticks);
    }
    if (ticks || force) {
        if (o->inst->anim) Step(o->inst->anim, ticks, force, o->inst->skel->frame == lbl_803D6A94[0]);
    }
    fn_8023CE74(o, (float)ticks * (1.0f / 300.0f));
    o->inst->Bounds();
    Profiler_Stop(0x1d);
}
