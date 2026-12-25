// Rope swing contact response: push the body out of the contact (c) along its normal by the penetration depth,
// re-anchor the two rope ends (local offsets self+0x1c / +0x2c) on the rope segment list (self+0x7c) and recompute
// the position along the rope (self+0x64 segment, self+0x70 distance).
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Moved { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void OnMoved(); };
struct Body { char p0[0x34]; Vec3f pos; Mtx33 rot; };
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts;
    int Count() { return n; }
    const Vec3f& Pos(int i) const { return pts[i].pos; }
};
struct Vehicle { char p0[0x40c]; Path path; };
struct Contact { char p0[0x18]; GP(Body) a; };
struct Follower {
    GP(Body) o; char p4[0x18]; Vec3f front; F32 radius; Vec3f back; char p38[0x2c]; S16 seg; char p66[2]; S32 last;
    char p6c[4]; F32 dist; char p74[8]; GP(Vehicle) veh;
};
extern "C" {
extern S32 lbl_80407084;                 // result: not handled
extern S32 lbl_80407094;                 // result: handled
int fn_80114794(Body* body, char* o, GP(Contact)* c, int a4, F32* t);   // in a3=1 out a5=1
int Contact__GetPlane(Contact*, Vec3f*, Vec3f*);   // out a2=3 a3=3
void fn_802C217C(Contact*, Vec3f*, Vec3f*, F32*, F32*);  // in a2=3 a3=3 out a4=1 a5=1
int fn_80200618(Vehicle*, Vec3f*, int);                     // in a2=3
int fn_802005CC(Vehicle*, Vec3f*, Vec3f*, F32*, float);   // in a2=3 out a3=3 a4=1
int fn_80144698(Follower*);
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
extern "C" S32 fn_801438C0(Follower* s, char* o, GP(Contact) c, int a4)
{
    F32 t;
    Vec3f p, n;
    if (!fn_80114794(s->o, o, &c, a4, &t) || !Contact__GetPlane(c, &p, &n)) return lbl_80407084;
    F32 da, db;
    fn_802C217C(c, &p, &n, &da, &db);
    float k = 0.001f;
    if (s->o == c->a) {
        Flip(n);
        if (t >= 0.0f) k += (1.0f - t) * db;
        else k += db - t * da;
    } else {
        if (t >= 0.0f) k += (1.0f - t) * da;
        else k += da - t * db;
    }
    s->o->pos += n * k;
    ((Moved*)s->o)->OnMoved();
    if (s->seg < s->veh->path.Count() - 1) {
        Vec3f q = s->back * s->o->rot + s->o->pos;
        fn_80200618(s->veh, &q, s->last);
    }
    {
        Vec3f q = s->front * s->o->rot + s->o->pos;
        fn_80200618(s->veh, &q, s->seg);
        Vec3f hit;
        F32 frac;
        int i = fn_802005CC(s->veh, &q, &hit, &frac, s->radius);
        if (!i) {
            s->seg = 1;
            s->dist = 0.0f;
        } else {
            s->seg = i;
            s->dist = frac * (s->veh->path.Pos(s->seg) - s->veh->path.Pos(s->seg - 1)).Length();
        }
    }
    fn_80144698(s);
    return lbl_80407094;
}
