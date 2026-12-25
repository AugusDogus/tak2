#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F70;                 // pi / 2
float asinf(float);                // asinf
float atan2f(float, float);         // atan2f
}
struct Rot3 : Mtx33 {
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline float Y(const Vec3f& v) { return v.y; }
struct Inventory {
    char p0[0x90];
    F32 wingTime;        // 0x90
    char p94[0x2c];
    F32 finTime;         // 0xc0
    char pc4[0xec];
    S32 item;            // 0x1b0
    S32 p1b4;
    S32 nextItem;        // 0x1b8
    bool HasFins() const { return item == 0xe || nextItem == 0xe || finTime > 0.0f; }
    bool HasWings() const { return item == 0xa || nextItem == 0xa || wingTime > 0.0f; }
};
struct Avatar {
    char p0[0x40];
    Rot3 rot;            // 0x40
    char p64[0x308];
    F32 yaw;             // 0x36c
    char p370[0x5888];
    GP(Inventory) items; // 0x5bf8
};
struct SubState { S32 avatar; VS5(a) virtual void Enter(); };
struct State {
    GP(Avatar) avatar;
    S32 vt;
    GP(SubState) cur;    // 0x8
    GP(SubState) next;   // 0xc
    char s10[0x1ac];
    char s1bc[0x198];
    char s354[0x170];
    char s4c4[0x1c0];
    F32 f684;
    F32 pitch;           // 0x688
    F32 f68c, f690, f694;
    char p698[0x18];
    F32 f6b0;
    char p6b4[8];
    F32 f6bc, f6c0;
    char p6c4[0x14];
    F32 f6d8, f6dc;
};
// Start of the flying/swimming state: pitch and heading are taken from the avatar's forward axis (straight up or down
// falls back to +-pi/2 and the up axis for the heading), the motion accumulators are cleared, and the sub-state is
// chosen by what the avatar holds: item 0xe (or its time still running), item 0xa (or its time), else the plain one.
// Returns that state after entering it.
extern "C" SubState* fn_80151AF4(State* s)
{
    Vec3f v;
    v = s->avatar->rot.Fwd();
    if (Y(v) > 0.9999f) {
        s->pitch = -lbl_80406F70;
        v = s->avatar->rot.Up();
        Flip(v);
    } else if (Y(v) < -0.9999f) {
        s->pitch = lbl_80406F70;
        v = s->avatar->rot.Up();
    } else {
        s->pitch = asinf(-Y(v));
    }
    s->avatar->yaw = Yaw(v);
    s->f690 = 0.0f;
    s->f694 = 0.0f;
    s->f6d8 = 0.0f;
    s->f6dc = 0.0f;
    s->f68c = 0.0f;
    s->f6bc = 0.0f;
    s->f6c0 = 0.0f;
    s->f6b0 = 0.0f;
    s->f684 = 0.0f;
    if (s->avatar->items->HasFins())
        s->next = (SubState*)s->s354;
    else if (s->avatar->items->HasWings())
        s->next = (SubState*)s->s1bc;
    else
        s->next = (SubState*)s->s4c4;
    s->cur = s->next;
    s->cur->Enter();
    return s->cur;
}
