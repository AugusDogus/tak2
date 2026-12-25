#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Model { char pad[0x5c]; F32 height; };
struct Actor {
    U32 id; char pad4[0x34 - 4]; Vec3f pos; Mtx33 rot; Vec3f vel; char pad70[0x80 - 0x70]; GP(Model) model; char pad84[0x1fc - 0x84]; S32 kind;
    const Vec3f& Pos() const { return pos; }
    bool Is(const TypeId* t) const { return (id & t->mask) == t->value; }
};
struct Node { GP(Actor) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x2c]; GP(Node) head; Node* Next(Node* n) { if (n) return n->next; return head; } };
struct Seek {
    Vec3f pos; F32 yaw; F32 pitch; F32 range; F32 best; F32 hyst; F32 yawCone; F32 pitchCone; GP(Actor) cur; GP(Actor) sticky;
};
struct Missile;
extern "C" {
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F88;               // degrees -> radians
extern F32 lbl_803D5280[];             // game time
extern GP(Actors) gActorMgr;        // actor lists
extern char gEvents[];
extern TypeId kClass_Enemy[], kClass_Fighter[], lbl_803C5E7C[], kClass_Simple[];
float atan2f(float, float);         // atan2
void CEventDispatcher_SendTo(char*, int, Seek*, Missile*, Actor*);   // in a3=12f
void fn_8007E458(Seek*, Actor*);          // consider a target
int fn_8007F7A8(Missile*);
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float HalfAngle(float deg) { return lbl_80406F88 * deg * 0.5f; }
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; NormFast(Self(r)); return r; }
struct Missile {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char pad70[0x1f8 - 0x70];
    Mtx33 inv; char pad21c[0x30c - 0x21c]; Vec3f force; char pad318[0x364 - 0x318]; F32 startTime;
    char pad368[0x3dc - 0x368]; GP(Actor) target; char pad3e0[0x44c - 0x3e0]; S32 spent;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void AddForce(const Vec3f& f) { force += MulCol(inv, f); }
    float Yaw() const { const Vec3f* v = &vel; return Atan2(v->x, v->z); }
    float Pitch() const { const Vec3f* v = &vel; return Atan2(-v->y, sqrtf(v->x * v->x + v->z * v->z)); }
};

// Seeker missile: without a target, search the actor list for the nearest target inside a
// 15 x 10 degree cone around the flight direction (range 20; type-specific actors are asked by
// message, enemies and some actors are tested directly) and keep it; once armed (0.15s) and while
// the target is valid, steer toward its centre (model height +0x5c / 2) with strength 50 and damp
// the velocity direction (-25) through the orientation and body matrices into the force.
extern "C" void fn_8007D7B4(Missile* o)
{
    Seek s;
    if (o->spent) return;
    if (!o->target) {
        s.yawCone = HalfAngle(30.0f);
        s.pitchCone = HalfAngle(20.0f);
        s.pos = o->pos;
        float range = 20.0f;
        s.cur = o->target;
        s.range = range;
        s.best = range * range;
        s.hyst = range * range;
        s.sticky = o->target;
        s.yaw = o->Yaw();
        s.pitch = o->Pitch();
        for (Node* n = gActorMgr->head; n; n = gActorMgr->Next(n)) {
            Actor* a = n->obj;
            if (a->Is(kClass_Enemy)) {
                CEventDispatcher_SendTo(gEvents, 0x200e2, &s, o, a);
            } else if (a->Is(kClass_Fighter) || a->Is(lbl_803C5E7C)) {
                fn_8007E458(&s, a);
            } else if (a->Is(kClass_Simple)) {
                switch (a->kind) {
                case 0x3f: case 0x40: case 0xd6: case 0xdc:
                    fn_8007E458(&s, a);
                    break;
                }
            }
        }
        if (s.cur) o->target = s.cur;
    }
    if (o->startTime + 0.15f > lbl_803D5280[0]) return;
    if (!o->target) return;
    if (!fn_8007F7A8(o)) {
        o->target = 0;
        return;
    }
    Actor* t = o->target;
    if (!t) return;
    const float push = 50.0f, damp = -25.0f;
    float dy = (t->Pos().y - o->Pos().y) + t->model->height * 0.5f;
    Vec3f d(t->Pos().x - o->Pos().x, dy, t->Pos().z - o->Pos().z);
    Vec3f a = Unit(d) * push;
    a = MulCol(o->Rot(), a);
    o->AddForce(a);
    Vec3f v = o->vel;
    Vec3f e = Unit(v) * damp;
    e = MulCol(o->Rot(), e);
    o->AddForce(e);
}
