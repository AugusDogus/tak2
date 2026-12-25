#include "math/vec.h"
struct M4 { F32 m[4][4]; };
struct Geo { char pad0[2]; U16 flags; };
struct Pose { char pad0[0x10]; S32 count; };
struct Actor { char pad0[0xb0]; S32 lit; char padb4[0x14]; F32 glow; };
struct Extra { S32 f0; S32 slots[2]; S32 fc; S32 f10; S32 ref; GP(Actor) actor; };
struct LightSet { char pad0[0x50]; U32 flags; };
struct Anim { char pad0[0xe]; U16 flags; };
struct LightMgr {
    U32 count, count2, nAmbient, nDir, nPoint;
    char pad14[0x1c];
    S32 f30, f34, f38;
    int Ready() const { int r = 0; if (f30 && f38) r = 1; return r; }
};
struct Inst {
    U8 b0, b1;
    U16 flags;
    GP(void) mats[2];
    GP(Pose) pose;          // 0x0c
    M4 mtx;                 // 0x10
    char pad50[0x10];
    Vec3f lo, hi;           // 0x60, 0x6c
    GP(void) model;         // 0x78
    char pad7c[0x10];
    F32 alpha;              // 0x8c
    GP(Anim) anim;          // 0x90
    GP(Extra) extra;        // 0x94
    char pad98[2];
    U16 lit;                // 0x9a
    char pad9c[4];
    GP(LightSet) lights;    // 0xa0
    F32 lightScale;         // 0xa4
    U32 Bits() const { return *(U32*)this; }
    int Posed() const { int r = 0; if (pose && pose->count) r = 1; return r; }
    Vec3f Center() const { return (hi + lo) * 0.5f; }
};
struct Lods { GP(Geo) geo[2]; };
extern "C" {
extern S32 lbl_803D6A94[];
extern GP(Inst) lbl_804057E4;
extern S32 lbl_804057E8;
extern S32 lbl_804057F4;
extern LightMgr lbl_803D617C;
extern M4 lbl_803D6038;
void RenderState__Change(int, int);
int fn_802B1F64(float);
void fn_80276178(Inst*);
void fn_8023C8D4(Actor*);
Vec3f fn_8023C7B0(Actor*);
void SceneLights__ApplyAmbient(Vec3f, float);
void fn_80277740(LightSet*, U32);
void fn_80277998(LightSet*, Vec3f*, U32, int);
void fn_80277F80(LightSet*, int, float, float);
void fn_80278618(LightSet*, int, Vec3f*, U32);
void fn_802BA708(Vec3f);
void fn_8027933C(LightMgr*, int);
void RenderInstance__DrawModel(Inst*, float, M4*);
void fn_80275E7C(Inst*, float, S32*, F32*, Lods*);
int fn_802993EC(void);
void TextureAnim__Apply(Anim*);
void fn_802B23A0(int);
void fn_802BA2C4(int);
M4* fn_802B7538(Anim*);
void MatrixStack__Load(M4*);
void MatrixStack__LoadIdentity(void);
void fn_802B1D28(int);
void fn_802B1D44(int);
void fn_802B410C(Geo*, M4*, void*, Pose*);
void fn_8028AC74(void);
}
// Hands the geometry to the renderer with the z write flag set.
#define SUBMIT_GEO(o, g, m, level, zwrite) \
    do { \
        RenderState__Change(6, zwrite); \
        fn_802B410C(g, m, o->mats[level], o->pose); \
    } while (0)
// Draws the geometry and puts the render states back.
#define DRAW_GEO(o, g, m, level, zwrite, stencil) \
    do { \
        SUBMIT_GEO(o, g, m, level, zwrite); \
        if (stencil) \
            fn_802B1D44(3); \
        RenderState__Change(6, 1); \
        RenderState__Change(7, fn_802B1F64(0.0f)); \
        RenderState__Change(8, fn_802B1F64(1.0f)); \
        RenderState__Change(0x1a, fn_802B1F64(1.0f)); \
    } while (0)
// Draws an instance at distance dist: lights, fade, both levels of detail while they blend.
extern "C" void fn_80276990(Inst* o, float dist)
{
    lbl_804057E4 = o;
    o->extra->fc = lbl_803D6A94[0];
    RenderState__Change(1, !(o->flags & 2));
    float alpha = o->alpha;
    if (alpha == 0.0f)
        return;
    M4* m = &o->mtx;
    RenderState__Change(9, !(o->flags & 0x40));
    RenderState__Change(0x10, !(o->flags & 0x200));
    if (o->Bits() & 0x8010) {
        fn_80276178(o);
        m = &lbl_803D6038;
    }
    int glow = 0;
    Actor* a = 0;
    if (o->extra->actor) {
        a = o->extra->actor;
        if (a->lit) {
            glow = 1;
            fn_8023C8D4(a);
            SceneLights__ApplyAmbient(fn_8023C7B0(a), a->glow);
        }
    }
    if (lbl_803D617C.Ready()) {
        if (o->lights && (o->lit & 1)) {
            lbl_804057F4 = 0;
            RenderState__Change(0x17, 1);
            if (!(o->lights->flags & 8))
                fn_80277740(o->lights, o->lit);
            int posed = o->Posed();
            int near = o->Posed();
            Vec3f c;
            c = o->Center();
            fn_80277998(o->lights, &c, o->lit, posed);
            fn_80277F80(o->lights, near, o->lightScale, dist);
            fn_80278618(o->lights, posed, &c, o->lit);
            if (glow)
                fn_802BA708(fn_8023C7B0(a));
        } else if (!lbl_804057F4) {
            fn_8027933C(&lbl_803D617C, 0);
            lbl_804057F4 = 1;
        }
    }
    if (o->b1 & 0x20) {
        if (o->b1 & 2)
            RenderState__Change(6, 0);
        RenderState__Change(0x1e, fn_802B1F64(o->alpha));
        RenderInstance__DrawModel(o, dist, m);
        return;
    }
    S32 idx;
    F32 t;
    Lods lods;
    fn_80275E7C(o, dist, &idx, &t, &lods);
    float sum = 0.0f;
    for (int i = t < 1.0f; i >= 0; i--) {
        float eps = 1e-7f;
        Geo* g = lods.geo[i];
        int level = idx + i;
        if (g && !(__builtin_fabsf(t) < eps)) {
            int zwrite = 1;
            float k;
            int fade = (g->flags & 0x800) != 0;
            if (i != 0) {
                if (fade) {
                    zwrite = 0;
                    k = 1.0f - t;
                } else {
                    k = 1.0f;
                    RenderState__Change(7, fn_802B1F64(-1.0f));
                    RenderState__Change(8, fn_802B1F64(-dist));
                }
            } else {
                k = t;
                RenderState__Change(7, fn_802B1F64(0.0f));
                RenderState__Change(8, fn_802B1F64(-dist));
            }
            if (o->flags & 0x200)
                zwrite = 0;
            if (o->b1 & 2)
                zwrite = 0;
            float w = alpha * k;
            lbl_804057E8 = level;
            int stencil = 0;
            RenderState__Change(0x1e, fn_802B1F64(w));
            sum += w;
            if ((g->flags & 0x40) && !(o->pose && o->pose->count))
                return;
            if (!fn_802993EC()) {
                if (o->anim)
                    TextureAnim__Apply(o->anim);
                fn_802B23A0(0);
                fn_802BA2C4(2);
                if (o->anim && (o->anim->flags & 1))
                    MatrixStack__Load(fn_802B7538(o->anim));
                else
                    MatrixStack__LoadIdentity();
                if (o->b1 & 0x10) {
                    RenderState__Change(3, 8);
                    stencil = 1;
                    fn_802B1D28(3);
                }
            }
            DRAW_GEO(o, g, m, level, zwrite, stencil);
        }
    }
    if (!(__builtin_fabsf(sum) >= 1e-7f))
        o->extra->fc = 0;
    if (glow)
        fn_8028AC74();
    lbl_804057E4 = 0;
}
