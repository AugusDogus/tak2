#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Mat3 : Mtx33 {
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Body30 {
    char p0[0x28];
    S32 carrier;
    char p2c[4];
    VS8(a) VS8(b) VS1(c)
    virtual void Moved();
    VS2(d)
    virtual void Slot20();
};
struct Player : Body30 {
    Vec3f pos;
    Mat3 rot;
    Vec3f vel;
    char p70[0x2fc];
    F32 yaw;
    char p370[4];
    S32 follow, target;
    char p37c[0x500];
    F32 heading;
};
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(char) handle;
};
extern "C" {
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
Player* CAvatar_GetMount(char*);              // current mount
void fn_800DE1CC(Player*);
int fn_8012A15C(char*, int);
int fn_80250BD4(Player*, void*);
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Player state: thrown off the mount (state machine s+0xf0). Takes over the mount's velocity (+0.5 up), lifts the
// player 0.75 and moves it and its velocity 1.75 behind the mount's facing, copies the mount's yaw, stops the mount
// rising (velocity y clamped to 0), clears the mount's rider fields and detaches.
extern "C" void fn_80155DCC(Ride* s)
{
    CAvatar_StartAnimation(s->pl, 0x300, 1, 1, 0, 1);
    fn_800DE1CC(CAvatar_GetMount(s->handle));
    Vec3f vel = CAvatar_GetMount(s->handle)->vel;
    Vec3f n = vel;
    s->pl->vel = n;
    n.Normalize();
    AddY(s->pl->vel, 0.5f);
    AddY(s->pl->pos, 0.75f);
    Vec3f back;
    back = CAvatar_GetMount(s->handle)->rot.Fwd();
    SetY(back, 0.0f);
    back *= -1.75f;
    s->pl->pos += back;
    s->pl->vel += back;
    s->pl->yaw = CAvatar_GetMount(s->handle)->heading;
    s->pl->Moved();
    s->pl->Slot20();
    if (!(Y(vel) <= 0.0f)) {
        SetY(vel, 0.0f);
        CAvatar_GetMount(s->handle)->vel = vel;
    }
    if (CAvatar_GetMount(s->handle)) {
        Player* m = CAvatar_GetMount(s->handle);
        m->follow = 0;
        m->carrier = 0;
        m->target = 0;
    }
    fn_8012A15C(s->handle, 0);
    fn_80250BD4(s->pl, 0);
}
