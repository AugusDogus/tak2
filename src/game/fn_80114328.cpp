#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct CamCtl {
    char pad[0xc];
    VS4(a)
    virtual int Mode();                  // slot 4
};
struct Player;
struct Object;
struct Next {
    char pad[4];
    VS8(a) VS8(b) VS2(c)
    virtual void Touch(Object* other, int arg);   // slot 18
};
struct TypeId { U32 id, mask; int Is(U32 v) const { return (v & mask) == id; } };
struct Rot : Mtx33 { Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Msg { char pad[4]; };
struct ObjectBase { U32 type; char p4[0x40 - 4]; Rot rot; char p64[0x194 - 0x64]; };
struct Object : ObjectBase, Msg {
    char p198[0x1fc - 0x198];
    S32 kind;
    char p200[0x27c - 0x200];
    Vec3f mount;
    Vec3f Mount() const { return mount; }
};
struct CamSlot { char pad[0x44]; S32 on; };
struct Rig {
    char pad[0x70];
    char slots[0x10];
    GP(CamCtl) ctl;
    int Mode() { if (!ctl) return 0; return ctl->Mode(); }
};
struct Script {                          // +0x115c
    char pad[0x13a0 - 0x115c];
    Vec3f goal;
    char p13ac[4];
    Vec3f vel;
    char p13bc[0x13d4 - 0x13bc];
    S32 timer;
};
struct Player {
    char pad[0x34];
    Vec3f pos;
    char p40[0x32c - 0x40];
    S32 state;
    char p330[0x408 - 0x330];
    GP(Next) next;
    char p40c[0x115c - 0x40c];
    Script script;
    char p13d8[0x5bc4 - 0x13d8];
    GP(Rig) rig;
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern TypeId kClass_Simple[];              // type id {value, mask}
extern char gEvents[];              // message hub
void CEventDispatcher_Send(void*, int, void*, void*, void*);
int fn_80146D00(Script*, int);           // start scripted state
void CActor_MarkForDeath(void*, float);
CamSlot* CameraList_Find(void*, int);
}
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
// Player touches an object. A mount of type 0xc2 (unless the player is already in state 2) starts the approach: the
// mount point is 13 units behind the mount's attach point (+0x27c) along its forward axis, the approach velocity
// (p+0x13b0) is 6.5 toward it, and scripted sub-state 0x15 begins. Every touch is then passed on to p+0x408.
extern "C" void fn_80114328(Player* p, Object* other, int arg)
{
    if (kClass_Simple[0].Is(other->type) && other->kind == 0xc2 && p->state != 2) {
        CEventDispatcher_Send(gEvents, 0x200ee, 0, p, (Msg*)other);
        p->script.goal = Unit(other->rot.Fwd());
        p->script.goal *= -13.0f;
        p->script.goal += other->Mount();
        p->script.vel = p->script.goal - p->Pos();
        p->script.vel.Normalize();
        p->script.vel *= 6.5f;
        p->script.timer = 0;
        AddY(p->pos, 0.1f);
        fn_80146D00(&p->script, 0x15);
        CActor_MarkForDeath(p, 3.5f);
        if (p->rig->Mode() == 0x10) CameraList_Find(p->rig->slots, 0x10)->on = 1;
    }
    p->next->Touch(other, arg);
}
