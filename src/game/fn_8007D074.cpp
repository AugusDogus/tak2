#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Actor {
    U32 id; char pad4[0x34 - 4]; Vec3f pos; char pad40[0x80 - 0x40]; GP(char) model; char pad84[0x1fc - 0x84]; S32 kind;
    char pad200[0x27c - 0x200]; Vec3f aim;
    const Vec3f& Pos() const { return pos; }
    Vec3f Aim() const { return aim; }
    bool Is(const TypeId* t) const { return (id & t->mask) == t->value; }
};
struct Node { GP(Actor) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x20]; GP(Node) head; Node* Next(Node* n) { if (n) return n->next; return head; } };
struct LevelInfo { S32 f0; S32 world; };
struct Globals {
    char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4]; GP(Actor) players[2]; U32 count;
    Actor* Get(unsigned i) { return i < count ? players[i] : 0; }
};
struct Light { char pad[0x10]; Vec3f pos; };
extern "C" {
extern GP(Globals) gWorld;
extern GP(Actors) gActorMgr;          // actor lists
extern F32 lbl_803D5280[];               // game time
extern TypeId kClass_Fighter[], kClass_Simple[];
int ts_GetVarInt(char*, int, const char*);  // model int property
int fn_8020CAE0(int);                    // random index below n
}
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; NormFast(Self(r)); return r; }
struct Missile {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char pad70[0x1f8 - 0x70];
    Mtx33 inv; char pad21c[0x30c - 0x21c]; Vec3f force; char pad318[0x364 - 0x318]; F32 startTime;
    char pad368[0x374 - 0x368]; GP(Actor) owner; char pad378[0x3dc - 0x378]; GP(Actor) target;
    char pad3e0[0x420 - 0x3e0]; GP(Light) light; char pad424[0x44c - 0x424]; S32 spent;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void AddForce(const Vec3f& f) { force += MulCol(inv, f); }
};

// Homing missile, armed 0.3s after launch: pick a target if none (missiles fired by player 1's
// controller pick a random enemy of type 0x23/0x25, else player 2; others chase player 1), then
// steer toward it (aim point +0x27c for actors) with strength 50 (25 on level type 0x16, where
// the steering keeps its vertical part) and damp the velocity direction (-25 / -12.5), through
// the orientation and body matrices into the force (+0x30c); the light (+0x420) follows.
extern "C" void fn_8007D074(Missile* o)
{
    if (o->spent) return;
    if (o->startTime + 0.3f > lbl_803D5280[0]) return;
    if (!o->target) {
        if ((Actor*)ts_GetVarInt(o->owner->model, 3, "controlActor") == gWorld->Get(0)) {
            GP(Actor) found[2];   // no bound check in the original
            int n = 0;
            for (Node* nd = gActorMgr->head; nd; nd = gActorMgr->Next(nd)) {
                Actor* a = nd->obj;
                if (a->Is(kClass_Fighter) && (a->kind == 0x25 || a->kind == 0x23)) found[n++] = a;
            }
            if (n > 0) o->target = found[fn_8020CAE0(n)];
            else o->target = gWorld->Get(1);
        } else {
            o->target = gWorld->Get(0);
        }
    }
    if (o->target) {
        float push = 50.0f, damp = -25.0f;
        if (gWorld->info->world == 0x16) {
            push *= 0.5f;
            damp *= 0.5f;
        }
        Vec3f d;
        if (o->target->Is(kClass_Simple)) d = o->target->Aim() - o->Pos();
        else d = o->target->Pos() - o->Pos();
        Vec3f a = Unit(d) * push;
        if (gWorld->info->world != 0x16) SetY(a, 0.0f);
        a = MulCol(o->Rot(), a);
        o->AddForce(a);
        Vec3f v = o->vel;
        Vec3f e = Unit(v) * damp;
        e = MulCol(o->Rot(), e);
        o->AddForce(e);
    }
    if (o->light) o->light->pos = o->pos;
}
