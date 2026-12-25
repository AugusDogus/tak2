#include "port/types.h"
#include "math/vec.h"
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct TypeId { S32 value, mask; };
struct Actor { S32 type; char pad4[0x30]; Vec3f pos; char pad40[0x1bc]; S32 state; };
struct Model { char pad[0x104]; U32 flags; };
struct Inv;
struct Player {
    char pad[0x34]; Vec3f pos; char pad40[0x30]; Vec3f vel; char pad7c[4]; GP(Model) model; char pad84[0x18c]; S32 m210;
    char pad214[0xe4]; F32 m2f8; char pad2fc[0x14]; F32 m310; char pad314[0x58]; F32 yaw;
    char pad370[0x5888]; GP(Inv) inv; char pad5bfc[0x768]; GP(Actor) held; char pad6368[0x1bc]; S32 m6524;
    char pad6528[0x22c]; F32 charge;
};
struct Mount {
    char pad[0x27e4]; S32 turnOn; F32 turnTime; F32 yaw; F32 turnRate; char pad27f4[0x30]; S32 on;
    void SetY(S32 o, float z, float t, float a) { turnOn = o; yaw = a; turnRate = z; turnTime = t; }
};
struct Ability { GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x20c]; F32 hist[3]; };
// Request for a grab target near a point.
struct Request { Vec3f pos; F32 m0c, m10, m14, yaw; S32 m1c; GP(Actor) found; F32 m24, m28; };
extern "C" {
extern TypeId kClass_Enemy[];               // class id / mask
extern char gEvents[];                 // listener set
extern F32 lbl_80406F68;                    // pi
extern F32 lbl_80406F6C;                    // 2 pi
extern F32 lbl_80406F88;                    // degrees to radians
extern F32 lbl_80406F8C;                    // radians to degrees
int Camera__TryComputeHeadingBetweenXZPoints(Vec3f*, float, float, F32*);   // heading to a point
int fn_8010F17C(Player*);                   // component active
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);    // set an animation input
int fn_801152A8(Player*);                   // current stance
int CAvatar_StartAnimation(Player*, int, int, int, int, int);  // start a move
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);          // drain the item meter
int fn_8011B814(Inv*, int, int);
int fn_8011B9B8(Inv*, int, int, float);     // give an item
void fn_8012D804(Ability*, int);            // change stance
void fn_8012EC78(Ability*, int);
float fn_80182684(Inv*, int);
void CEventDispatcher_Send(void*, int, void*, void*, void*);  // deliver a request
int ts_GetCurrentScript(Model*, int);               // current animation id
}
static inline bool IsType(Actor* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Fabs(float x) { return __builtin_fabsf(x); }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Follower swing-to-grab animation: depending on the follower's state id (+0x5500..0x5503 / 0x3e00 family) and how far its heading is
// from the tracked headings (+0x300), start the matching animation, drain the energy meter and record the grab heading.
extern "C" void fn_8012C6E0(Ability* s)
{
    int a = (S16)ts_GetCurrentScript(s->pl->model, 0);
    int st = fn_801152A8(s->pl);
    ts_GetCurrentScript(s->pl->model, 1);
    if (st > 2) return;
    if (s->pl->m210 > 2) return;
    if (!fn_8010F17C(s->pl)) return;
    fn_8011B9B8(s->pl->inv, 5, 0, 1.0f);
    fn_8011B814(s->pl->inv, 5, 0);
    if (s->mount->on) {
        fn_8012EC78(s, 1);
        if (s->pl->held && IsType(s->pl->held, kClass_Enemy) && s->pl->held->state == 0x30) {
            CAvatar_StartAnimation(s->pl, 0x500, 0, 1, 1, 1);
            return;
        }
        if (s->pl->charge > 0.55f) {
            s->pl->charge = 0.0f;
            if (s->pl->m6524 > 1 && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m2f8)) {
                s->pl->model->flags |= 0x40000;
                fn_8011B0F8(s->pl->inv, 0, s->pl->m2f8);
                fn_8012D804(s, 2);
                if (a == 0x5502) CAvatar_StartAnimation(s->pl, 0x5602, 0, 1, 0, 1);
                else CAvatar_StartAnimation(s->pl, 0x5603, 0, 1, 0, 1);
            } else {
                fn_8012D804(s, 2);
                s->pl->model->flags &= ~0x40000;
                if (st == 2) CAvatar_StartAnimation(s->pl, 0x5600, 0, 1, 0, 1);
                else CAvatar_StartAnimation(s->pl, 0x5601, 0, 1, 0, 1);
            }
            return;
        }
        CActor_SetAnimScriptVarInt(s->pl, "rattleSwingRequest", 1, 0);
        float yaw = s->mount->yaw;
        float deg;
        for (int i = 0; i < 3; i++) {
            deg = Fabs(WrapPi(yaw - s->hist[i]) * lbl_80406F8C);
            if (deg > 100.0f) break;
        }
        if (deg > 150.0f && (a & 0xff00) == 0x3e00) {
            if (s->pl->m6524 > 1 && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m310)) {
                fn_8011B0F8(s->pl->inv, 0, s->pl->m310);
                s->pl->model->flags |= 0x40000;
            } else {
                s->pl->model->flags &= ~0x40000;
            }
            float back = yaw + lbl_80406F68;
            Request q;
            q.pos = s->pl->pos;
            q.m10 = 3.0f;
            q.m14 = -70.0f;
            q.yaw = back;
            q.m1c = 0;
            q.found = 0;
            q.m0c = 0.0f;
            q.m24 = 0.0f;
            q.m28 = 0.0f;
            CEventDispatcher_Send(gEvents, 0x200dc, &q, s, 0);
            Zero(s->pl->vel);
            if (q.found) {
                Vec3f d;
                d = q.found->pos - q.pos;
                d.Normalize();
                F32 ang;
                Camera__TryComputeHeadingBetweenXZPoints(&q.pos, q.found->pos.x, q.found->pos.z, &ang);
                ang *= lbl_80406F88;
                s->pl->yaw = ang + lbl_80406F68;
            } else {
                s->pl->yaw = back;
            }
            s->mount->SetY(1, 0.0f, 1.0f, s->pl->yaw);
            s->pl->model->flags |= 0x1000;
            CAvatar_StartAnimation(s->pl, 0x4200, 0, 1, 0, 1);
        } else if ((a & 0xff00) != 0x3e00) {
            if (a == 0x5501) CActor_SetAnimScriptVarInt(s->pl, "thwarkSwingState", 1, 0);
            else CActor_SetAnimScriptVarInt(s->pl, "thwarkSwingState", 0, 0);
            if (s->pl->m6524 > 1 && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m310)) {
                fn_8011B0F8(s->pl->inv, 0, s->pl->m310);
                s->pl->model->flags |= 0x40000;
                CAvatar_StartAnimation(s->pl, 0x3e00, 0, 1, 0, 1);
            } else {
                s->pl->model->flags &= ~0x40000;
                CAvatar_StartAnimation(s->pl, 0x3e00, 0, 1, 0, 1);
            }
        } else {
            if (fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m310)) {
                s->pl->model->flags |= 0x40000;
                fn_8011B0F8(s->pl->inv, 0, s->pl->m310);
            } else {
                s->pl->model->flags &= ~0x40000;
            }
        }
    }
    fn_8012D804(s, 0);
    s->pl->charge = 0.0f;
}
