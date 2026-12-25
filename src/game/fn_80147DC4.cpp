#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
extern struct Clock { F32 dt; char p4[28]; } lbl_803D5278;   // frame time
extern char gEvents[];              // message hub
extern char lbl_8034BA74[];              // animation channel name
void CEventDispatcher_Send(char*, int, void*, void*, void*);
Vec3f fn_8023BF5C(void*, int);           // node position
void fn_802AD470(int, float);            // playback rate of a channel
int Skeleton__FindBoneByName(char*, S32*, char*);
unsigned fn_802B0008(char*);             // current animation frame
unsigned Animation__GetLength(int);               // frame count
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float LengthSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Max(float a, float b) { if (a < b) a = b; return a; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Model { U16 id, flags; char p4[8]; GP(char) anims; char p10[0x104]; S32 anim; };
struct Base {
    char p0[0x30];
    VS8(a) VS3(b)
    virtual void Hide(int on);           // slot 11
    VS4(c)
    virtual void Refresh();              // slot 16
};
struct Actor : Base {
    Vec3f pos;
    char p40[0x24];
    Vec3f vel, push;
    char p7c[4];
    GP(Model) model;
    char p84[0x2a4 - 0x84];
    F32 heading;
    char p2a8[0x36c - 0x2a8];
    F32 yaw;
};
struct Player : Actor {
    char p370[0x64dc - 0x370];
    GP(Actor) held;
    char* Held() { Actor* h = held; return h ? (char*)h + 0x194 : 0; }
};
struct Target {
    char p0[0x24c];
    Vec3f pos;
    char p258[4];
    Vec3f vel;
    char p268[0x14];
    GP(Actor) mount;
    S32 kind;
};
struct State {
    GP(Player) o;
    char p4[0xf0];
    S32 state, on;
    char pfc[0x1c];
    U8 node;
    char p119[3];
    GP(Target) target;
    char p120[0xf0];
    F32 rate, dist;
    Vec3f from;
};
// Scripted player state: late per-frame part (after fn_80147944). Sub-state 21 walks the player toward the target
// point at the target's velocity, slowing the animation on the way, and hides the player on arrival; 7 reports the
// animation progress and refreshes the held object; 17 keeps the player on the mount's bone.
extern "C" void fn_80147DC4(State* s)
{
    Vec3f next, d, a, b;   // a and b: only their frame space is visible in the retail code
    switch (s->state) {
    case 21: {
        Target* t = s->target;
        Player* o = s->o;
        next = o->pos + t->vel * lbl_803D5278.dt;
        d = t->pos - next;
        if (LengthSq(d) > 0.45f * 0.45f) {
            if (t->kind) {
                s->rate = Max(s->rate - LengthSq(s->from - next) / s->dist * 0.25f, 0.05f);
                PORT_TEMP0(S32, chan);
                Skeleton__FindBoneByName(o->model->anims, &chan, lbl_8034BA74);
                fn_802AD470(chan, s->rate);
            }
            s->o->pos = next;
        } else if (t->kind == 0 && (o->model->flags & 1) == 0) {
            o->Hide(1);
        }
        break;
    }
    case 7: {
        unsigned cur = fn_802B0008((char*)(Model*)s->o->model + 0x108);
        float a = WrapPi((float)cur / (float)Animation__GetLength(s->o->model->anim) * lbl_80406F6C);
        PORT_TEMP0(S32, ang);
        ang = (int)(a * 1000.0f);
        CEventDispatcher_Send(gEvents, 0x20011, &ang, s, s->o->Held());
        s->o->held->Refresh();
        break;
    }
    case 17:
        s->o->pos = fn_8023BF5C(s->target->mount, s->node);
        s->o->yaw = s->target->mount->heading;
        Zero(s->o->vel);
        Zero(s->o->push);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 18: case 19: case 20: case 22:
        break;
    }
}
