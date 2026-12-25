// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff_c: vsret=3 vargs=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rot : Mtx33 { Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }   // by value, as in the original
// space of a moving object; slots 6, 8 and 9 convert a vector
struct Basis {
    VS6(a)
    virtual Vec3f s6(const Vec3f&);
    VS1(b)
    virtual Vec3f s8(const Vec3f&);
    virtual Vec3f s9(const Vec3f&);
};
struct Model;
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Mover {
    char p0[0x40];
    Mtx33 rot;
    char p64[0xc];
    Vec3f spin;
    char p7c[0x1c];
    GP(Basis) basis;
};
struct Player {
    char p0[0x80];
    GP(Model) model;
    char p84[0x158];
    U32 flags;
    char p1e0[0x1a0];
    Rot rot;
    Vec3f vel;
    char p3b0[0x4];
    F32 yaw;
};
struct Contact { S32 on; GP(Mover) mover; S32 id; F32 dist; };
struct State {
    GP(Player) pl;
    char p4[0x27e0];
    S32 mode;
    char p27e8[0xc];
    S32 f27f4;
    F32 speed;
    char p27fc[0x20];
    S32 f281c;
    S32 f2820;
    Contact hit;
    Vec3f n;
    char p2840[0x4];
    Vec3f pos;
    char p2850[0x8];
    Contact cur;
    Vec3f curPos;
    char p2874[0x4];
    Vec3f dir;
    Vec3f normal;
    Vec3f local;
    Vec3f slide;
    F32 turn;
    F32 curSpeed;
    char p28b0[0x20];
    S32 f28d0;
};
extern "C" int fn_802ABEEC(Model*, int);

// Latch the follow target (p+0x2824/0x2828) and derive its aim vectors (p+0x2868..0x28a8).
extern "C" void fn_80131DD0(State* p)
{
    p->cur.on = p->hit.on;
    p->curPos = p->pos;
    p->f28d0 = 1;
    p->cur.mover = p->hit.mover;
    p->cur.dist = p->hit.dist;
    if ((S16)fn_802ABEEC(p->pl->model, 0) == 0x3e00) {
        if (!(p->speed <= 2.0f)) p->speed = 2.0f;
    }
    p->curSpeed = p->speed;
    if (p->cur.on) {
        p->pl->flags &= ~4;
        p->cur.id = p->hit.id;
        Mover* c = p->hit.mover;
        if (c) {
            float yaw = p->pl->yaw;
            Vec3f v = c->spin * c->rot;
            p->turn = yaw - v.Ref().y;
            Basis* b = c->basis;
            v = p->pl->rot.Fwd();
            p->dir = b->s9(v);
            p->local = b->s6(p->curPos);
            p->normal = b->s9(p->n);
            v = b->s8(p->curPos);
            v = p->pl->vel - v;
            v -= p->n * Dot(v, p->n);
            p->slide = b->s9(v);
        } else {
            p->slide = p->pl->vel - p->n * (p->pl->vel * p->n).Ref().Sum();
            p->normal = p->n;
        }
    }
    if (p->f281c) p->mode = 5;
    if (p->f2820) p->f27f4 = 4;
}
