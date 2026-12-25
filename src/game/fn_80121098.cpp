#include "port/types.h"
#include "math/vec.h"
struct Player;
struct Ride;
struct Handle;
extern "C" {
extern char gEvents[];   // message dispatcher
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
void* fn_8012A2F0(Handle*);
void CEventDispatcher_Send(void*, int, void*, void*, void*);   // post event
int fn_8012A15C(Handle*, void*);
void fn_80121568(Ride*);
}
struct Rot : Mtx33 { Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Mount { char p0[0x40]; Rot rot; };
struct Handle { char p0[0x538]; GP(Mount) ridden; };
struct Probe { char pad[4]; virtual void Set(S32* v); };
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;
    char p70[0x3e0 - 0x70];
    GP(Probe) under;
};
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(Handle) handle;
    char pf4[0x80];
    F32 speed;
    char p178[0x18];
    S32 f190;
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Handle the HUD button message `msg` (obj = the object it concerns).
extern "C" void fn_80121098(Ride* s, U32 msg, int, Mount* obj)
{
    Vec3f v;
    switch (msg & 0xffff) {
    case 0x82:
        s->speed = 0.0f;
        s->f190 = 0;
        CAvatar_StartAnimation(s->pl, 0x2900, 1, 1, 0, 1);
        break;
    case 0x21:
        if (s->handle->ridden) CEventDispatcher_Send(gEvents, 0x30021, 0, s, fn_8012A2F0(s->handle));
        break;
    case 0x77:
        if (s->handle->ridden) {
            CAvatar_StartAnimation(s->pl, 0x1b00, 1, 1, 0, 1);
            v = s->handle->ridden->rot.Fwd();
            v.Normalize();
            v = v * 30.0f;
            SetY(v, 3.5f);
            s->pl->vel = v;
            AddY(s->pl->pos, 1.0f);
            PORT_TEMP0(S32, off);
            off = 0;
            s->pl->under->Set(&off);
            fn_80121568(s);
        }
        break;
    case 0x2c:
        if (s->handle->ridden) {
            CAvatar_StartAnimation(s->pl, 0x1b00, 1, 1, 0, 1);
            v = s->handle->ridden->rot.Fwd();
            v.Normalize();
            v = v * 7.0f;
            SetY(v, 2.0f);
            s->pl->vel = v;
            AddY(s->pl->pos, 0.5f);
            PORT_TEMP0(S32, off);
            off = 0;
            s->pl->under->Set(&off);
            fn_80121568(s);
        }
        break;
    case 0x23:
        if (obj == s->handle->ridden) fn_8012A15C(s->handle, 0);
        break;
    }
}
