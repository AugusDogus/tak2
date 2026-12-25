#include "port/types.h"
#include "math/vec.h"
struct Sphere { Vec3f c; F32 r; };
struct M44 {
    F32 m[4][4];
    void SetRow(int i, const Vec3f& v) { m[i][0] = v.x; m[i][1] = v.y; m[i][2] = v.z; }
};
struct Player { char pad[0x2c4]; Vec3f pos; char pad2[0x31c - 0x2d0]; S32 kind; const Vec3f& Pos() const { return pos; } };
struct Emitter {
    U32 id;
    U32 flags;
    S32 kind;
    U16 tex;
    GP(Vec3f) anchor;
    Vec3f pos;
    char pad20[0x2c - 0x20];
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
    S32 x98;
    GP(F32) alpha;
    F32 xa0;
    S32 xa4;
    F32 baseInterval;
    S32 jitter;
    GP(Vec3f) axis;
    char padb4[0xbc - 0xb4];
    S32 xbc;
    S32 xc0;
    S32 xc4;
    char padc8[0xf4 - 0xc8];
    GP(Emitter) parent;
    F32 fade0;
    F32 fade1;
    F32 scale1;
    F32 fade2;
    F32 scale2;
    S32 x10c;
    int Side() const {
        if (flags & 0x1000) return 0;
        if (flags & 0x2000) return 1;
        if (flags & 0x4000) return 2;
        if (flags & 0x8000) return 3;
        return -1;
    }
};
extern "C" {
extern F32 lbl_803D67F0[];
extern F32 lbl_803D67EC[];
extern Sphere lbl_803D616C;
extern Mtx33 lbl_803D60B8;
float sinf(float);
float cosf(float);
int ParticleEmitter_Kill(unsigned);
Player* SceneMgr__FindSceneByType(int);
Player* SceneMgr__FindSceneInListByType(Player*, int);
int Emitter__SetEmitRate(unsigned, float, int);
void Emitter__ResetEmissionState(Emitter*);
Vec3f* fn_802926DC(Emitter*);
char* fn_8029B680(void);
char* fn_8029B6B0(void);
int fn_80271F4C(char*, Sphere*, int);
float fn_8029243C(float, int);
void fn_8028E998(int);
void fn_8028E9A4(int);
void fn_8028D870(int kind, int tex, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* acc, float t, float size, float alpha, int jitter,
                 int flags, float w, int id, int a, int b, int c);
void fn_80295050(Emitter*, int);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f t;
    Vec3f& r = t;
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
    return t;
}
static inline bool IsBad(float f) { return (*(unsigned*)&f & 0x7f800000) == 0x7f800000; }
static inline Vec3f MulBy(Vec3f& v, const M44& M)
{
    v.Set(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0],
          v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1],
          v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2]);
    return v;
}

// Per-frame update of a particle emitter: lifetime, distance LOD and fading, visibility, then one particle per interval.
// flags: low 3 bits = shape (1 and 4 orbit the anchor, 2 emits against the velocity, 3 emits a mirrored pair, 5 is a
// special emitter, 6 fades with the player distance), 0x1000..0x8000 = side index, 0x20 needs a moving parent,
// 0x10000 follows its parent, 0x40000 visible, 0x80000 one-shot, 0x100000 unscaled time.
extern "C" void fn_80293840(Emitter* e)
{
    Vec3f P;
    PORT_TEMP0(Vec3f, q);
    PORT_TEMP0(Vec3f, Q);
    PORT_TEMP0(Vec3f, dir);
    PORT_TEMP0(Vec3f, acc);
    Vec3f off;
    PORT_TEMP0(Vec3f, dirB);
    PORT_TEMP0(Vec3f, dirC);
    Vec3f d;
    M44 M;
    PORT_TEMP0(F32, speed);
    F32* ps = 0;
    unsigned mode = e->flags & 7;
    int side = e->Side();
    float dt;
    if (e->flags & 0x100000) dt = lbl_803D67F0[0];
    else dt = lbl_803D67EC[0];
    if (e->life != 0.0f) {
        e->life -= dt;
        if (e->life <= 0.0f) {
            ParticleEmitter_Kill(e->id);
            return;
        }
    }
    e->timer -= dt;
    if (mode == 5) e->timer = 0.0f;
    e->angle += e->spin * dt;
    e->flags &= ~0x400;
    float dist = 3.39e38f;
    if (e->nearDist < 1000.0f || mode == 6) {
        for (Player* p = SceneMgr__FindSceneByType(0); p; p = SceneMgr__FindSceneInListByType(p, 0)) {
            if (p->kind == 0) {
                float s = LenSq(*e->anchor - p->Pos());
                if (!(s >= dist)) dist = s;
            }
        }
        dist = sqrtf(dist);
    }
    if (!(e->nearDist >= 1000.0f)) {
        float iv = e->baseInterval;
        if (dist >= e->farDist) iv = 100.0f;
        else if (!(dist <= e->nearDist)) {
            float r = 1.0f / iv;
            r = r * (e->farDist - dist) / (e->farDist - e->nearDist);
            iv = 1.0f / r;
            if (!(iv <= 100.0f)) iv = 100.0f;
        }
        Emitter__SetEmitRate(e->id, iv, 1);
        if (iv == 100.0f) return;
    }
    float scale = 1.0f;
    float alpha = *e->alpha;
    if (mode == 6) {
        if (!(dist >= e->fade0)) {
            alpha = 0.0f;
            Emitter__SetEmitRate(e->id, 100.0f, 1);
        } else {
            if (e->interval == 100.0f) Emitter__SetEmitRate(e->id, e->baseInterval, 1);
            if (!(dist >= e->fade1)) {
                scale = e->scale1;
                alpha *= (dist - e->fade0) / (e->fade1 - e->fade0);
            } else if (!(dist >= e->fade2)) {
                scale = e->scale1 + (e->scale2 - e->scale1) * (dist - e->fade1) / (e->fade2 - e->fade1);
            } else {
                scale = e->scale2;
            }
        }
    }
    if (e->flags & 0x20) {
        if (!(LenSq(*e->vel) >= 1.0f)) {
            Emitter__ResetEmissionState(e);
            return;
        }
    }
    if (e->flags & 0x10000) {
        e->pos = *fn_802926DC(e->parent);
        if (e->parent->flags & 0x80000) return;
    }
    int vis = 0;
    lbl_803D616C.c = *e->anchor;
    lbl_803D616C.r = e->radius;
    char* v = fn_8029B680();
    while (v) {
        if (fn_80271F4C(v, &lbl_803D616C, 0)) {
            vis = 1;
            v = 0;
        } else {
            v = fn_8029B6B0();
        }
    }
    if (!vis) {
        Emitter__ResetEmissionState(e);
        e->flags &= ~0x40000;
        return;
    }
    e->flags |= 0x40000;
    if (e->flags & 0x100) {
        Emitter__ResetEmissionState(e);
        e->flags &= ~0x100;
    }
    switch (mode) {
    case 0:
    case 2:
    case 3:
    default:
        P = *e->anchor;
        break;
    case 1:
    case 4: {
        float c = cosf(e->angle);
        float s = sinf(e->angle);
        P.Set(c, 0.0f, s);
        if (e->axis && !(e->axis->y >= 0.999f)) {
            Vec3f t, b;
            t = Vec3f(0.0f, 1.0f, 0.0f) - *e->axis * e->axis->y;
            NormFast(t);
            b = Cross(t, *e->axis);
            M.SetRow(0, t);
            M.SetRow(1, *e->axis);
            M.SetRow(2, b);
            MulBy(P, M);
        }
        P *= e->orbit;
        P += *e->anchor;
        break;
    }
    }
    float step = e->interval;
    if (e->jitter) step = fn_8029243C(step, e->jitter);
    if (e->distInterval != 0.0f && (e->nearDist == 1000.0f || !(dist >= e->nearDist))) {
        d = P - e->last;
        float moved2 = LenSq(d);
        if (!(moved2 <= e->distInterval * e->distInterval)) {
            d = P - e->prev;
            float fr = d.Length();
            float moved = sqrtf(moved2);
            if (!(__builtin_fabsf(fr) >= 1e-7f)) fr = moved;
            float st = dt * (e->distInterval / fr);
            if (e->timer > 0.0f || !(st >= step)) {
                step = st;
                e->timer = -dt * (moved / fr) + step;
            }
        }
    }
    if (!(e->timer <= 0.0f)) {
        e->f44 -= dt;
    } else {
        Vec3f* pd = 0;
        if (e->aim) {
            if (e->flags & 8) {
                dir = *e->aim;
                speed = dir.Length();
                pd = &dir;
                ps = &speed;
                dir.Normalize();
            } else {
                pd = &e->dir;
                ps = &e->speed;
            }
        } else if (e->vel) {
            switch (mode) {
            case 2:
            case 3:
                dir = *e->vel;
                pd = &dir;
                ps = &speed;
                dir *= e->velScale;
                speed = dir.Length();
                NormFast(dir);
                if (mode == 3) {
                    off = dir;
                    NormFast(off);
                    off = off * lbl_803D60B8;
                    dirB = off;
                    dirB.y += 0.7f;
                    off.x *= 0.1f;
                    off.z *= 0.1f;
                    NormFast(dirB);
                    dirC.Set(-dirB.x, dirB.y, -dirB.z);
                } else {
                    dir = Vec3f(-dir.x, -dir.y, -dir.z);
                    dir.y += 0.25f;
                    NormFast(dir);
                }
                break;
            }
        }
        Vec3f* pa = 0;
        if (e->accScale != 0.0f && e->vel) {
            acc = *e->vel;
            pa = &acc;
            acc *= e->accScale;
        }
        d = P - e->prev;
        while (e->timer <= 0.0f) {
            if (IsBad(e->timer) || e->timer < -1000.0f || !(step > 0.0f)) {
                e->timer = 0.0f;
                step = 0.01f;
            }
            float fr = e->timer / dt;
            int fl = 0;
            q = P + d * fr;
            if (e->flags & 0x100000) fl = 0x2000000;
            switch (e->flags & 7) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
                fn_8028E998(e->xbc);
                fn_8028E9A4(e->xc0);
                fn_8028D870(e->kind, e->tex, &q, pd, ps, pa, -e->timer, e->size * scale, alpha, e->x94, fl, e->xa0,
                            side, e->xc4, e->x10c, 0);
                break;
            case 5:
                fn_80295050(e, side);
                break;
            case 3:
                Q = q;
                Q.x += off.x;
                Q.z += off.z;
                fn_8028E998(e->xbc);
                fn_8028E9A4(e->xc0);
                fn_8028D870(e->kind, e->tex, &Q, &dirB, ps, pa, -e->timer, e->size * scale, alpha, e->x94, fl, e->xa0,
                            side, e->xc4, e->x10c, 0);
                Q = q;
                Q.x -= off.x;
                Q.z -= off.z;
                fn_8028E998(e->xbc);
                fn_8028E9A4(e->xc0);
                fn_8028D870(e->kind, e->tex, &Q, &dirC, ps, pa, -e->timer, e->size * scale, alpha, e->x94, fl, e->xa0,
                            side, e->xc4, e->x10c, 0);
                break;
            }
            e->last = q;
            e->f44 = e->timer;
            e->timer += step;
        }
    }
    e->prev = P;
    if (e->flags & 0x80000) ParticleEmitter_Kill(e->id);
}
