#include "port/types.h"
#include "math/vec.h"
struct Draw { char pad[0x50]; char x50[0x10]; char x60[0x10]; };
struct Proj {
    char pad0[8];
    F32 fov, aspect;
    char pad10[0x68 - 0x10];
    S32 dirtyA;
    char pad6c[0x88 - 0x6c];
    S32 dirtyB;
    void SetFov(float f) { if (fov != f) { fov = f; dirtyB = 1; dirtyA = 1; } }
    void SetAspect(float f) { if (aspect != f) { aspect = f; dirtyB = 1; dirtyA = 1; } }
};
struct View {
    char pad0[8];
    GP(char) mtx;
    Proj proj;
    char frustum[0x284 - 0x98];
    char inv[0x40];
    Vec3f pos;
};
struct Plane { Vec3f n; F32 d; };
struct Portal {
    S32 x0;
    GP(Draw) draw;
    U16 tex;
    char pada[2];
    char xform[0xc];
    Vec3f c0, c1, c2, c3;                 // corners
    Plane plane;
    char pad58[0x98 - 0x58];
    S32 w, h;
};
extern "C" {
extern F32 lbl_80406F8C;                  // radians to degrees
extern S32 lbl_80406028, lbl_8040602C;    // static object guards
extern View lbl_803D57AC;
extern char lbl_803D6148[], lbl_803D5B54[];
int Frustum__TestSphereAndAABBIn(char*, char*, char*, int, int, int);
int View__InitOffscreen(Proj*);
int atexit(void (*)(void));
void fn_80298A5C(void);
int fn_802B139C(View*, View*);
void fn_801C98DC(Vec3f*, Vec3f*, Vec3f*);
void fn_8020C6D4(Vec3f*, char*, char*, char*);
int fn_8020E6CC(char*, char*);
void fn_802B7088(Proj*, int, int);
float acosf(float);                 // acosf
float tanf(float);                 // tanf
void fn_802C0368(int, int);
void fn_80275DE0(Draw*);
void fn_80275DD0(Draw*);
void fn_8029C0F8(View*, int);
void TexBind__CopyFramebuffer(void);
}
static inline float Dot(const Vec3f& u, const Vec3f& w) { return (u * w).Ref().Sum(); }
static inline float SafeAcos(float c)
{
    if (c < -1.0f) c = -1.0f;
    if (c > 1.0f) c = 1.0f;
    return acosf(c);
}
static inline void Init(View* v) { View__InitOffscreen(&v->proj); }
extern "C" void fn_80298A60(Portal* a, View* b)
{
    Proj* proj = &b->proj;
    if (!Frustum__TestSphereAndAABBIn(b->frustum, a->draw->x50, a->draw->x60, 0, 0, 0)) return;
    if (!(Dot(a->plane.n, b->pos) + a->plane.d > 0.0f)) return;
    if (!lbl_80406028) {
        Init(&lbl_803D57AC);
        lbl_80406028 = 1;
        atexit(fn_80298A5C);
    }
    fn_802B139C(&lbl_803D57AC, b);
    fn_801C98DC(&a->plane.n, &b->pos, &b->pos);
    if (!lbl_8040602C) lbl_8040602C = 1;
    fn_8020C6D4(&b->pos, a->xform, lbl_803D6148, lbl_803D5B54);
    b->mtx = lbl_803D5B54;
    fn_8020E6CC(lbl_803D5B54, b->inv);
    fn_802B7088(proj, a->w, a->h);
    Vec3f u, w;
    u = a->c2 - b->pos;
    w = a->c3 - b->pos;
    float dh = Dot(u, w);
    float ah = u.Length();
    float bh = w.Length();
    float h = SafeAcos(dh / (ah * bh));
    u = a->c0 - b->pos;
    w = a->c1 - b->pos;
    float dv = Dot(u, w);
    float av = u.Length();
    float bv = w.Length();
    float v = SafeAcos(dv / (av * bv));
    proj->SetFov(v * lbl_80406F8C);
    proj->SetAspect(tanf(h * 0.5f) / tanf(v * 0.5f));
    fn_802C0368(a->tex, 0);
    fn_80275DE0(a->draw);
    fn_8029C0F8(b, 1);
    fn_80275DD0(a->draw);
    TexBind__CopyFramebuffer();
    fn_802B139C(b, &lbl_803D57AC);
}
