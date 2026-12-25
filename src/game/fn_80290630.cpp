// Per-frame update of one particle: lifetime, range / volume culling, frame animation, animated size and colour channels,
// homing, movement with the optional collision callback (bounce / die / stick / damp by the template's mode), world ray tests,
// gravity, wind (`wind` != 0), drag, ground snapping, path following, spin and the two scalar tracks at the end.
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Key { F32 value; char pad[0x1c]; U8 kind; char pad2[3]; };
struct Template {
    S32 id;
    U8 fpsLo, fpsHi;
    U8 life, lifeVar;
    S8 dir[3];
    U8 bounce;
    U16 frame0, frame1;
    U16 width, height;
    U8 widthVar, heightVar;
    U8 heightKey;
    U8 collide;
    char pad18[0x48 - 0x18];
    F32 gravity, drag, spinDrag;
    U32 flags;
    Key keys[6];
    char pad130[0x154 - 0x130];
    U16 child;
};
// Path object (vptr at +0x14): position and direction at a distance.
struct Path { char pad[0x14]; VS1(a) virtual Vec3f Pos(float); virtual Vec3f Dir(float); };
struct Particle {
    U32 id;
    U32 flags;
    S32 type;
    GP(Template) tmpl;
    Vec3f pos;
    Vec3f vel;
    F32 life, invLife;
    F32 f30;
    F32 speed;
    Vec3f rot;
    Vec3f spin;
    F32 step, f54, f58, f5c;
    GP(Vec3f) target;
    Vec3f dir;
    F32 radius;                 // or the address of a path or volume, see Link
    Vec3f f74;
    F32 dist;
    F32 f84, f88, f8c, f90;
    F32 f94, f98, f9c, fa0;
    U8 color[4];
    U16 frame;
    S8 frameDir;
    char padab;
    F32 fac, fb0;
};
struct Seg { Vec3f a, b; };
struct Hit { Vec3f pos; };
struct Hit2 { Vec3f pos, nrm; };
extern "C" {
extern F32 lbl_803D67F0[];              // frame time (unscaled)
extern F32 lbl_803D67EC[];              // frame time
extern char lbl_803D67D4[];             // optional collision callback
extern S32 gSplashes;                // dynamic object world
extern S32 gWater;                // static world
extern const F32 lbl_80406F6C;          // 2 pi
int AABB__ContainsPoint(char*, Vec3f*);
int fn_80292544(int, int);
float fn_802922DC(Particle*, int);      // animated channel value
int Particle__UpdateColor(Particle*, float);
void fn_80291FA4(Particle*, int, Vec3f*, Vec3f*);   // spawn the follow-up effect
void Particle__FreeEntry(Particle*);            // free the particle
Vec3f fn_80291C08(Vec3f*, Vec3f*);      // reflect
void fn_80287EC4(Vec3f*, Vec3f*, int);
int fn_802FC184(int, Seg*, Hit*, int);
int fn_802FC390(int, int, int, Hit*, Vec3f*);
int fn_802DD678(int, Seg*, Hit2*, int);
float CPath_GetLength(Path*);               // path length
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetX(Vec3f& v, float x) { v.x = x; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline U8 Color(float v, float s) { float c = v * 255.0f; return (U8)(int)(s * c); }
static inline char* Link(Particle* p) { return PORT_F(GP(char), &p->radius, 0); }
static inline Vec3f operator+(const Vec3f& a, float k) { return Vec3f(a.x + k, a.y + k, a.z + k); }
static inline Vec3f operator+=(Vec3f& a, float k) { a = a + k; return a; }
static inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Die(Particle* p)
{
    fn_80291FA4(p, p->tmpl->child, 0, 0);
    Particle__FreeEntry(p);
}

extern "C" void fn_80290630(Particle* p, int wind)
{
    PORT_TEMP0(Vec3f, prev);
    PORT_TEMP0(Vec3f, hp);
    PORT_TEMP0(Vec3f, hn);
    float dt;
    if (p->flags & 0x2000000) dt = lbl_803D67F0[0];
    else dt = lbl_803D67EC[0];
    if (p->step >= 0.0f) {
        dt = p->step;
        p->step = -1.0f;
    }
    if (p->life != 0.0f) {
        p->life -= dt;
        if (p->life <= 0.0f) {
            Die(p);
            return;
        }
    }
    if (p->flags & 0x40000) {
        if (LenSq(p->pos - p->f74) > p->radius) {
            Die(p);
            return;
        }
    }
    if ((p->flags & 0xa0000) == 0x20000) {
        if (!AABB__ContainsPoint(Link(p) + 0xd0, &p->f74)) {
            Die(p);
            return;
        }
    }
    p->fac -= dt;
    while ((p->flags & 0x200) && p->fac < 0.0f) {
        p->frame += p->frameDir;
        if (p->frame > p->tmpl->frame1) {
            switch (p->tmpl->flags & 0x3000000) {
            case 0:
                p->frame = p->tmpl->frame0;
                break;
            case 0x1000000:
                p->frame = p->tmpl->frame1 - 1;
                p->frameDir = -1;
                break;
            case 0x2000000:
                p->frame = p->tmpl->frame1;
                p->flags &= ~0x200;
                break;
            }
        } else if (p->frame < p->tmpl->frame0) {
            p->frame = p->tmpl->frame0 + 1;
            p->frameDir = 1;
        }
        p->fac += p->fb0;
        if (p->tmpl->flags & 0x10) p->fb0 = 1.0f / (float)fn_80292544(p->tmpl->fpsLo, p->tmpl->fpsHi);
    }
    if (p->flags & 0x180) {
        if (p->flags & 0x80) {
            float w = p->f9c;
            p->f94 = w * fn_802922DC(p, 0);
        }
        if (p->flags & 0x100) {
            float h = p->fa0;
            p->f98 = h * fn_802922DC(p, p->tmpl->heightKey);
        }
    }
    if (p->flags & 0x78) {
        if (p->tmpl->flags & 0x4000000) {
            if (p->flags & 8) p->color[0] = Color(fn_802922DC(p, 2), p->f5c);
            if (p->flags & 0x10) p->color[1] = Color(fn_802922DC(p, 3), p->f5c);
            if (p->flags & 0x20) p->color[2] = Color(fn_802922DC(p, 4), p->f5c);
        } else if (p->flags & 8) {
            Particle__UpdateColor(p, fn_802922DC(p, 2));
        }
        if (p->flags & 0x40) p->color[3] = Color(fn_802922DC(p, 5), p->f58);
    }
    if (p->target) {
        p->vel = *p->target - p->pos;
        p->vel.Normalize();
        p->vel *= p->speed;
    }
    if (!(p->flags & 0x10000)) {
        prev = p->pos;
        p->pos += p->vel * dt;
        if (PORT_F(GP(char), lbl_803D67D4, 0) && (p->tmpl->collide & 3) && !(prev == p->pos)) {
            PORT_TEMP0(S32, mat);
            PORT_TEMP0(Vec3f, cur);
            cur = p->pos;
            if (PORT_FNAT(int, (Vec3f*, Vec3f*, Vec3f*, Vec3f*, S32*, int, int), lbl_803D67D4, 0)
                (&cur, &prev, &hp, &hn, &mat, p->tmpl->collide & 1, (p->tmpl->collide >> 1) & 1)) {
                fn_80291FA4(p, mat, &hp, &hn);
                switch (p->tmpl->flags & 0x18000000) {
                case 0x8000000:
                    p->pos = prev;
                    p->vel = fn_80291C08(&p->vel, &hn);
                    p->vel *= (float)p->tmpl->bounce * (4.0f / 255.0f);
                    break;
                case 0:
                    Particle__FreeEntry(p);
                    return;
                case 0x10000000:
                    p->pos = hp;
                    p->flags |= 0x10000;
                    break;
                case 0x18000000:
                    p->vel *= (float)p->tmpl->bounce * (4.0f / 255.0f);
                    break;
                }
                if (p->tmpl->flags & 0x40000) {
                    Zero(p->spin);
                    p->flags &= ~2;
                }
                if (p->tmpl->flags & 0x80000) p->flags &= ~0x200;
            }
        }
        if ((p->tmpl->collide & 4) && !(p->flags & 0x800000) && !(prev == p->pos)) {
            PORT_TEMP0(Seg, seg);
            seg.a = prev * 3.0f - p->pos * 2.0f;
            seg.b = p->pos;
            PORT_TEMP0(Hit, hit);
            int idx = fn_802FC184(gSplashes, &seg, &hit, 0);
            if (idx != -1) {
                if (p->tmpl->collide & 8) fn_802FC390(gSplashes, 3, idx, &hit, &p->vel);
                Die(p);
                return;
            }
            PORT_TEMP0(Hit2, hit2);
            if (fn_802DD678(gWater, &seg, &hit2, 0)) {
                Die(p);
                return;
            }
        }
        if (p->tmpl->gravity != 0.0f) SetY(p->vel, p->tmpl->gravity * dt + Y(p->vel));
        if (wind && !(p->tmpl->flags & 0x1000)) {
            int n = 1;
            if (p->tmpl->flags & 0x4000) n = 3;
            PORT_TEMP0(Vec3f, a);
            PORT_TEMP0(Vec3f, b);
            a = p->pos;
            b = p->vel;
            fn_80287EC4(&a, &b, n);
            p->pos = a;
            p->vel = b;
        }
        if (p->tmpl->drag != 0.0f) {
            float k = p->tmpl->drag * dt;
            if (k > 0.0f) {
                p->vel += k;
            } else {
                if (!(k > -0.9f)) k = -0.9f;
                p->vel += p->vel * k;
                if ((p->flags & 0x400000) && __builtin_fabsf(Y(p->vel)) < 1e-7f) p->flags = (p->flags & ~4) | 0x200000;
            }
        }
    }
    if (p->tmpl->collide & 0x10) {
        PORT_TEMP0(Seg, s);
        PORT_TEMP0(Hit, h);
        s.a = p->pos;
        s.a.y -= 1.0f;
        s.b = p->pos;
        s.b.y += 1.0f;
        if (fn_802FC184(gSplashes, &s, &h, 0) != -1) {
            SetY(p->pos, h.pos.y);
        } else {
            PORT_TEMP0(Hit2, h2);
            if (!fn_802DD678(gWater, &s, &h2, 0)) {
                Die(p);
                return;
            }
            SetY(p->pos, h2.pos.y);
            p->dir = h2.nrm;
        }
    }
    if (p->flags & 0x1000000) {
        p->dist += p->speed * dt;
        if (p->dist >= CPath_GetLength((Path*)Link(p))) {
            Die(p);
            return;
        }
        p->pos = ((Path*)Link(p))->Pos(p->dist) + p->f74;
        p->vel = ((Path*)Link(p))->Dir(p->dist);
        p->vel *= p->speed;
    }
    if (p->flags & 2) {
        p->rot += p->spin * dt;
        if (X(p->rot) < -lbl_80406F6C * 0.75f) {
            while (X(p->rot) < -lbl_80406F6C * 0.75f) SetX(p->rot, X(p->rot) + lbl_80406F6C);
        } else {
            while (X(p->rot) > lbl_80406F6C * 0.25f) SetX(p->rot, X(p->rot) - lbl_80406F6C);
        }
        if (Y(p->rot) < -lbl_80406F6C * 0.75f) {
            while (Y(p->rot) < -lbl_80406F6C * 0.75f) SetY(p->rot, Y(p->rot) + lbl_80406F6C);
        } else {
            while (Y(p->rot) > lbl_80406F6C * 0.25f) SetY(p->rot, Y(p->rot) - lbl_80406F6C);
        }
        if (Z(p->rot) < -lbl_80406F6C * 0.75f) {
            while (Z(p->rot) < -lbl_80406F6C * 0.75f) SetZ(p->rot, Z(p->rot) + lbl_80406F6C);
        } else {
            while (Z(p->rot) > lbl_80406F6C * 0.25f) SetZ(p->rot, Z(p->rot) - lbl_80406F6C);
        }
        if (p->tmpl->spinDrag != 0.0f) {
            float k = p->tmpl->spinDrag * dt;
            if (k > 0.0f) p->spin += k;
            else p->spin += p->spin * k;
        }
    }
    if (p->tmpl->flags & 1) {
        p->dir = p->vel;
        p->dir.Normalize();
    }
    p->f84 += p->f88 * dt;
    if (p->f84 < 0.0f) {
        p->f84 = 0.0f;
        p->f88 = 0.0f;
    }
    p->f8c += p->f90 * dt;
    p->flags &= ~0x80000;
}
