#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct Ent { U32 id; char a[4]; U16 fl; char b[0x82]; };
struct Mgr { char a[0x18]; GP(Ent) tab; Ent* Get(unsigned h) { return &tab[h >> 16]; } };
struct O {
    char pad[0x18]; GP(Vec3f) base; char pad1[0x30 - 0x1c];
    F32 time; S32 cur; S32 n; GP(U32) h; GP(Vec3f) a; GP(Vec3f) b;
    F32 f48; S32 i4c; F32 f50; F32 f54; S32 i58; F32 f5c; F32 f60; S32 i64; F32 f68; S32 i6c;
    S32 burst; F32 f74; F32 f78;
    GP(F32) p7c; GP(F32) p80; GP(F32) p84; GP(F32) p88; GP(F32) p8c; GP(F32) p90; GP(F32) p94;
    F32 f98;
};
extern "C" {
extern Mgr lbl_803D7078;
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern char lbl_8040605C[1];
void fn_802A4D0C(unsigned, int);
void fn_802A4C90(unsigned);
float fn_802A5174(float, int);
float fn_801CDF9C(void*, float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline void Move(Vec3f& d, float x, float y, float z) { d.Set(d.x + x, d.y + y, d.z + z); }
extern "C" int fn_802A1F68(O* o, float dt)
{
    o->time -= dt;
    if (!(o->time > 0.0f)) {
        float step = lbl_80406F6C / (float)o->burst;
        float ang = o->f98;
        for (int i = 0; i < o->burst; i++) {
            fn_802A4D0C(o->h[o->cur], 1);
            fn_802A4C90(o->h[o->cur]);
            if (o->f68 == 0.0f) {
                o->p7c[o->cur] = 0.0f;
                o->p80[o->cur] = ang;
                o->p84[o->cur] = fn_802A5174(o->f48, o->i4c);
                o->p88[o->cur] = fn_802A5174(o->f54, o->i58);
                o->p94[o->cur] = 0.0f;
            } else {
                o->p7c[o->cur] = fn_801CDF9C(lbl_8040605C, o->f50);
                o->p80[o->cur] = fn_801CDF9C(lbl_8040605C, lbl_80406F6C);
                o->p84[o->cur] = fn_802A5174(o->f48, o->i4c);
                o->p88[o->cur] = fn_802A5174(o->f54, o->i58);
                o->p94[o->cur] = fn_802A5174(o->f68, o->i6c);
            }
            if (!(o->p88[o->cur] > 0.0f)) o->p88[o->cur] = 0.1f;
            float r = fn_802A5174(o->f60, o->i64) * 0.5f;
            float a = Atan2(-(o->p84[o->cur] * o->f5c), o->p88[o->cur]);
            float s = fn_8018D424(a);
            float c = fn_8018D25C(a);
            o->p8c[o->cur] = r * c;
            o->p90[o->cur] = r * s;
            o->cur++;
            if (o->cur == o->n) o->cur = 0;
            ang += step;
        }
        o->time += o->f74;
        o->f98 = WrapPi(o->f98 + o->f78);
    }
    for (int i = 0; i < o->n; i++) {
        if (lbl_803D7078.Get(o->h[i])->fl & 4) {
            o->p7c[i] += o->p88[i] * dt;
            o->p80[i] += o->f5c * dt;
            float a = o->p80[i];
            float s = fn_8018D424(a);
            float c = fn_8018D25C(a);
            Vec3f p = *o->base;
            Move(p, o->p84[i] * s, o->p7c[i], o->p84[i] * c);
            Vec3f d(o->p8c[i] * c, o->p90[i], o->p8c[i] * -s);
            o->a[i] = p + d;
            o->b[i] = p - d;
            if (!(o->p7c[i] < o->f50)) fn_802A4D0C(o->h[i], 0);
            if (o->p94[i] != 0.0f) {
                o->p94[i] -= dt;
                if (!(o->p94[i] > 0.0f)) fn_802A4D0C(o->h[i], 0);
            }
        }
    }
    return 1;
}
