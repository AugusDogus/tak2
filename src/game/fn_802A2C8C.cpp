#include "port/types.h"
#include "math/vec.h"
struct Color { U8 r, g, b, a; };
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; };
struct VertBuf {
    GP(VbDesc) d;
    Vec3f& Pos(int i) { return *(Vec3f*)(d->data + i * d->stride); }
    U32& Col(int i) { return *(U32*)(d->data + (i * d->stride + d->colorOff)); }
};
struct Player { char pad[0x2c4]; Vec3f pos; const Vec3f& Pos() const { return pos; } };
struct Model { char a[0x34]; Vec3f pos; };
struct Arc { S32 ok, i4, i8; Vec3f from; };
struct Box { Vec3f hi, lo; };
struct Rec { Vec3f p; Vec3f d; Vec3f n; F32 u; F32 t; F32 fade; };
struct Tmpl { char a[0xc]; S32 vc; };
struct Strip {
    U32 id; S32 v4; U16 fl; S32 vc; GP(Model) model; char pad14[3]; U8 bone; F32 insetA, insetB;
    GP(Vec3f) from; GP(Vec3f) to; GP(Arc) arc; F32 radius, step; GP(Rec) recs; S32 n; S32 cur; F32 life;
    S32 mesh; GP(VertBuf) vb; Vec3f lo; Vec3f hi; GP(Tmpl) tmpl; Color color; F32 alpha; F32 colScale, alphaScale;
    GP(F32) bright; F32 minBright; GP(F32) fade; F32 range; F32 dist;
};
extern "C" {
Vec3f fn_8026FCB8(void* box);
void AABB__SetEmpty(void* box);
void fn_8026FA30(void* box, Vec3f*);
Player* SceneMgr__FindSceneByType(int);
Player* SceneMgr__FindSceneInListByType(Player*, int);
void fn_802A4D0C(unsigned, int);
void fn_802A4C90(unsigned);
int fn_8023BD8C(void*, int);
void fn_802A3A04(Strip*, float);
void fn_802A470C(Strip*, float);
float fn_802A4F04(Tmpl*, int, float);
void fn_802A507C(Tmpl*, Color*, float);
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (!(v <= hi)) return hi; return v; }
static inline float Abs(float v) { return __builtin_fabsf(v); }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
static inline float F(U8 v) { return (float)(unsigned)v; }
static inline void Scale(Color& c, float k) { c.r = (int)(k * F(c.r)); c.g = (int)(k * F(c.g)); c.b = (int)(k * F(c.b)); }
static inline float Ch(Tmpl* t, int n, float s) { float v = fn_802A4F04(t, n, s) * 255.0f; return v; }
// Ages the ribbon's points, adds the new ones and writes both edges to the vertex buffer.
extern "C" void fn_802A2C8C(Strip* o, float dt)
{
    if (!(o->fl & 4)) return;
    if (o->fl & 0x200) {
        Vec3f c;
        c = fn_8026FCB8(&o->lo);
        float best = 3.39e38f;
        for (Player* p = SceneMgr__FindSceneByType(0); p; p = SceneMgr__FindSceneInListByType(p, 0)) {
            float d = LenSq(p->Pos() - c);
            if (!(d >= best)) best = d;
        }
        o->dist = sqrtf(best);
        o->hi.x = Clamp(o->hi.x, -100000.0f, 100000.0f);
        SetY(o->hi, Clamp(Y(o->hi), -100000.0f, 100000.0f));
        SetZ(o->hi, Clamp(Z(o->hi), -100000.0f, 100000.0f));
        o->lo.x = Clamp(o->lo.x, -100000.0f, 100000.0f);
        SetY(o->lo, Clamp(Y(o->lo), -100000.0f, 100000.0f));
        SetZ(o->lo, Clamp(Z(o->lo), -100000.0f, 100000.0f));
        if (Abs(o->hi.x) < 0.0000001f || Abs(Y(o->hi)) < 0.0000001f || Abs(Z(o->hi)) < 0.0000001f) o->hi.Set(0.1f, 0.1f, 0.1f);
        if (Abs(o->lo.x) < 0.0000001f || Abs(Y(o->lo)) < 0.0000001f || Abs(Z(o->lo)) < 0.0000001f) o->lo.Set(-0.1f, -0.1f, -0.1f);
        o->dist -= (o->hi - o->lo).Length() * 0.5f;
        if (!(o->dist >= 0.0f)) o->dist = 0.0f;
        o->fl &= ~0x200;
    } else if (o->fl & 0x10) {
        Vec3f c;
        switch (o->fl & 3) {
        case 0: c = o->model->pos; break;
        case 1: c = *o->from; break;
        case 2: c = o->arc->from; break;
        case 3: c = o->recs->p; break;
        }
        float best = 3.39e38f;
        for (Player* p = SceneMgr__FindSceneByType(0); p; p = SceneMgr__FindSceneInListByType(p, 0)) {
            float d = LenSq(p->Pos() - c);
            if (!(d >= best)) best = d;
        }
        o->dist = sqrtf(best);
    } else {
        o->dist = 3.39e38f;
    }
    if (o->dist >= o->range) {
        if (o->fl & 0x10) {
            o->fl |= 0x80;
            o->fl &= ~8;
        } else {
            fn_802A4D0C(o->id, 1);
        }
        return;
    }
    if ((o->fl & 0x90) == 0x90) fn_802A4C90(o->id);
    int add = (o->fl >> 4) & 1;
    if (!(o->fl & 3) && !fn_8023BD8C(o->model, o->bone)) add = 0;
    if (add) {
        switch (o->fl & 3) {
        case 0:
        case 1: fn_802A3A04(o, dt); break;
        case 2: fn_802A470C(o, dt); break;
        case 3: break;
        }
    }
    for (int j = 0; j < o->n; j++) o->recs[j].t -= dt;
    float bright = 1.0f;
    if (o->bright) bright = Max(*o->bright, o->minBright);
    Color col;
    if (!o->tmpl) {
        col = o->color;
        col.r = (int)(F(col.r) * bright);
        col.g = (int)(F(col.g) * bright);
        col.b = (int)(F(col.b) * bright);
    }
    float fade = 1.0f;
    if (!(o->dist <= 5.0f)) fade -= (o->dist - 5.0f) / (o->range - 5.0f);
    if (o->fade) fade *= *o->fade;
    int n = 0;
    AABB__SetEmpty(&o->lo);
    o->fl |= 0x200;
    fn_802C0C7C(o->vb);
    int i = o->cur;
    Rec* r = &o->recs[i];
    while (r->t > 0.0f) {
        float age = r->t / o->life;
        float s = 1.0f - age;
        float w = r->u;
        if (o->tmpl) w *= fn_802A4F04(o->tmpl, 0, s);
        else w *= age;
        if (o->tmpl) {
            if (o->tmpl->vc < 0) {
                col.r = (int)(bright * Ch(o->tmpl, 2, s));
                col.g = (int)(bright * Ch(o->tmpl, 3, s));
                col.b = (int)(bright * Ch(o->tmpl, 4, s));
            } else {
                fn_802A507C(o->tmpl, &col, fn_802A4F04(o->tmpl, 2, s));
                Scale(col, bright);
            }
            col.a = (int)(fade * Ch(o->tmpl, 5, s) * o->recs[i].fade);
        } else {
            col.a = (int)(fade * o->alpha * age * o->recs[i].fade);
        }
        Vec3f p = r->p + r->d * w;
        fn_8026FA30(&o->lo, &p);
        o->vb->Pos(n) = p;
        o->vb->Col(n) = *(U32*)&col;
        n++;
        col.r = (int)(F(col.r) * o->colScale);
        col.g = (int)(F(col.g) * o->colScale);
        col.b = (int)(F(col.b) * o->colScale);
        col.a = (int)(F(col.a) * o->alphaScale);
        p = r->p - r->d * w;
        fn_8026FA30(&o->lo, &p);
        o->vb->Pos(n) = p;
        o->vb->Col(n) = *(U32*)&col;
        n++;
        i--;
        if (i < 0) i = o->n - 1;
        r = &o->recs[i];
        if (i == o->cur) break;
    }
    if (n <= 2) {
        o->fl &= ~8;
        if (!(o->fl & 0x10)) o->fl &= ~4;
    } else {
        o->fl |= 8;
        if (!(o->fl & 0x400)) n--;
        if (n < o->n * 2) {
            Vec3f p = o->vb->Pos(n - 1);
            for (; n < o->n * 2; n++) {
                o->vb->Pos(n) = p;
                o->vb->Col(n) = 0;
            }
        }
    }
    fn_802C0E3C(o->vb);
}
