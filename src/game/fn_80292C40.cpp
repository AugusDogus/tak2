#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
struct Emitter {
    U32 id;
    U32 flags;
    S32 kind;
    U16 tex;
    GP(Vec3f) anchor;
    Vec3f pos;
    F32 x20;
    char pad24[0x2c - 0x24];
    Vec3f prev;
    Vec3f last;
    F32 f44;
    GP(Vec3f) vel;
    GP(Vec3f) aim;
    Vec3f dir;
    F32 speed;
    F32 velScale;
    F32 accScale;
    F32 timer;
    F32 interval;
    F32 distInterval;
    F32 orbit;
    F32 angle;
    F32 spin;
    F32 radius;
    F32 nearDist;
    F32 farDist;
    F32 life;
    F32 size;
    S32 x94;
    F32 alphaValue;
    GP(F32) alpha;
    F32 xa0;
    GP(F32) xa4;
    F32 baseInterval;
    S32 jitter;
    GP(Vec3f) axis;
    char padb4[0xbc - 0xb4];
    S32 xbc;
    S32 xc0;
    S32 xc4;
    F32 xc8;
    F32 xcc;
    char padd0[0xf4 - 0xd0];
    GP(Emitter) parent;
    F32 fade0;
    F32 fade1;
    F32 scale1;
    F32 fade2;
    F32 scale2;
    S32 x10c;
};
struct Manager {
    char pad[0x584];
    S32 next584;
    S32 next588;
};
extern "C" {
extern Manager lbl_803D62B4;
extern F32 lbl_80406058[1];
Emitter* fn_8028D6C4(int);
float fn_801CDF9C(F32* p, float x);
int fn_802935D0(unsigned);
}
// Creates a particle emitter. type: 1 and 4 orbit the anchor, 2 and 3 emit along the velocity, 5 is a special emitter,
// 6 fades with the player distance.
extern "C" int fn_80292C40(int kind, unsigned type, int tex, Vec3f* anchor, Vec3f* vel, float velScale, Vec3f* aim, float accScale, int live,
                           float interval, int jitter, float size, float distInterval, float radius,
                           float life, float nearDist, int s0, int fixed, U16 pool, int side, float farDist, float t1,
                           float t2, float t3, float t4, float t5, float t6)
{
    int x584 = lbl_803D62B4.next584;
    lbl_803D62B4.next584 = 0;
    int x588 = lbl_803D62B4.next588;
    lbl_803D62B4.next588 = 0;
    Emitter* e = fn_8028D6C4(pool);
    if (!e) return 0;
    e->kind = kind;
    e->flags = (e->flags & ~7) | (U16)type | 0x100;
    if (side != -1) e->flags |= 0x1000 << side;
    e->tex = tex;
    e->anchor = anchor;
    e->interval = interval;
    e->timer = fn_801CDF9C(lbl_80406058, interval);
    e->distInterval = distInterval;
    e->radius = radius;
    e->baseInterval = interval;
    e->jitter = jitter;
    e->size = size;
    e->x94 = s0;
    e->alphaValue = 1.0f;
    e->alpha = &e->alphaValue;
    e->xa0 = 1.0f;
    e->xa4 = &e->xa0;
    e->xbc = x584;
    e->xc0 = x588;
    e->life = life;
    e->farDist = farDist;
    e->xc4 = 0;
    e->x10c = 0;
    e->nearDist = nearDist;
    if (!(nearDist < 999.0f)) e->nearDist = 1000.0f;
    e->xc8 = t1;
    e->xcc = 3.39e38f;
    e->fade0 = t2;
    e->fade1 = t3;
    e->scale1 = t4;
    e->fade2 = t5;
    e->scale2 = t6;
    fn_802935D0(e->id);
    e->aim = 0;
    e->vel = 0;
    switch (type) {
    case 0:
    case 1:
    case 6:
        if (aim) {
            e->aim = aim;
            if (live) {
                e->flags |= 8;
            } else {
                e->speed = aim->Length();
                e->dir = *aim;
                e->dir.Normalize();
            }
        }
        if (vel) {
            e->vel = vel;
            e->velScale = 0.0f;
            e->accScale = accScale;
        }
        break;
    case 4:
        e->vel = vel;
        e->velScale = velScale;
        e->accScale = accScale;
        break;
    case 2:
    case 3:
        e->vel = vel;
        e->velScale = velScale;
        e->accScale = accScale;
        e->flags |= 0x20;
        break;
    case 5:
        fixed = 0;
        e->x20 = 3.39e38f;
        e->accScale = 0.0f;
        e->velScale = 0.0f;
        e->flags |= 0x800;
        break;
    }
    if (fixed) {
        e->pos = *e->anchor;
        e->anchor = &e->pos;
        e->flags |= 0x10;
        e->vel = 0;
        e->distInterval = 0.0f;
        e->velScale = 0.0f;
        e->accScale = 0.0f;
        e->flags &= ~0x20;
    }
    return e->id;
}
