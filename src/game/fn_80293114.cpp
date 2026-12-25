#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
// Packed emitter definition.
struct EmitterDef {
    U16 tex;
    U8 type;
    U8 size;
    U8 sizeJitter;
    U8 flags;
    U8 dist;
    U8 spin;
    S16 turn;
    U16 radius;
    U16 nearDist;
    U16 farDist;
    U16 interval;
    U8 intervalJitter;
    U8 velScale;
    U8 accScale;
    U8 life;
    U8 lifeJitter;
    U8 xc8;
    U16 fade0;
    U16 fade1;
    U16 fade2;
    U8 scale1;
    U8 scale2;
};
struct Emitter {
    U32 id;
    U32 flags;
    char pad8[0x48 - 8];
    GP(Vec3f) vel;
    char pad4c[0x110 - 0x4c];
};
struct Manager {
    char pad[0x340];
    GP(void) defs[60];
    GP(Emitter) emitters;
};
extern "C" {
extern Manager lbl_803D62B4;
extern F32 lbl_80406F88;
EmitterDef* fn_80275B34(void*, int);
float fn_8029243C(float, int);
int fn_80292C40(int kind, unsigned type, int tex, Vec3f* anchor, Vec3f* vel, float velScale, Vec3f* aim, float accScale,
                int live, float interval, int jitter, float size, float distInterval, float radius, float life,
                float nearDist, int s0, int fixed, U16 pool, int side, float farDist, float t1, float t2, float t3,
                float t4, float t5, float t6);
int fn_80293540(unsigned, float, float, int);
}
static inline float Rad(float d) { return d * lbl_80406F88; }
static inline float PerS16(float max) { return max * 3.051851e-05f; }
// Creates particle emitter n of an actor kind from its packed definition; 0 if there is none.
extern "C" int fn_80293114(int kind, int n, Vec3f* anchor, Vec3f* vel, Vec3f* aim, int live, int axis, int fixed, U16 pool,
                           int side)
{
    if (!lbl_803D62B4.defs) return 0;
    EmitterDef* d = fn_80275B34(lbl_803D62B4.defs[kind], n);
    float life = fn_8029243C((float)d->life * 0.11764707f, d->lifeJitter);
    float interval = (float)d->interval * 0.0015259022f;
    int jitter = d->intervalJitter;
    if (!(d->flags & 2)) {
        interval = fn_8029243C(interval, jitter);
        jitter = 0;
    }
    if (d->size == 0) return 0;
    float size = (float)d->size * 0.039215688f;
    int sizeJitter = d->sizeJitter;
    if ((d->flags & 1) == 0) {
        size = fn_8029243C(size, sizeJitter);
        sizeJitter = 0;
    }
    int id = fn_80292C40(kind, d->type, d->tex, anchor, vel, (float)d->velScale * 0.01f, aim, (float)d->accScale * 0.01f,
                         live, interval, jitter, size, (float)d->dist * 0.039215688f, (float)d->radius * 0.015259022f, life,
                         (float)d->nearDist * 0.015259022f, sizeJitter, fixed, pool, side, (float)d->farDist * 0.015259022f,
                         (float)d->xc8 * 0.039215688f, (float)d->fade0 * 0.015259022f, (float)d->fade1 * 0.015259022f,
                         (float)d->scale1 * 0.039215688f, (float)d->fade2 * 0.015259022f, (float)d->scale2 * 0.039215688f);
    if (!id) return 0;
    Emitter* e = &lbl_803D62B4.emitters[(unsigned)id >> 16];
    if (e->vel && (d->flags & 4)) e->flags |= 0x20;
    if (d->type == 1 || d->type == 4)
        fn_80293540(id, (float)d->spin * 0.19607845f, (float)d->turn * PerS16(Rad(10000.0f)), axis);
    return id;
}
