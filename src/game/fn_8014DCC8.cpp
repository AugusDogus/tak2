// ppcdiff: vfill=1 vstk=0   (the ground-height virtual fills the first word of its record)
// ppcdiff-run: PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_ARGS=f1=5.0
// ppcdiff-run: PPC_ARGS=f1=-7.0
// ppcdiff-run: PPC_ARGS=f1=2000.0
// ppcdiff-run: PPC_ARGS=f1=-2000.0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
float fn_8018D25C(float);                // cosf
float fn_8018D424(float);                // sinf
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Body { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); };
struct Probe { char pad[4]; VS1(a) virtual void Get(F32* out); };
struct Player {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
    Vec3f angVel;                        // +0x70
    char p7c[0x2d0];
    Vec3f feet;                          // +0x34c
    Vec3f seat;                          // +0x358
    char p364[8];
    F32 yaw;                             // +0x36c
    char p370[0x60];
    GP(Probe) surface;                   // +0x3d0
    void Place() { pos = feet - seat * rot; }
    void Moved() { ((Body*)this)->Moved(); }
};
struct Config { F32 f0, f4, f8; };
struct State { char pad[4]; VS2(a) virtual void Enter(Vec3f* at, float ang); };
struct Swim {
    GP(Player) pl;
    GP(char) vt;
    GP(Config) cfg;
    char pc[0xa8];
    GP(State) cur;                       // +0xb4
    char pb8[0x25c];
    char ride[0x2a8];                    // +0x314
    S32 f5bc;
    char p5c0[0x24];
    Vec3f anchor;                        // +0x5e4
    F32 depth;                           // +0x5f0
};
// Places the player of a ride component (s) at `pos` facing `ang`: heading (player+0x36c, wrapped to +-pi, reset to 0
// outside +-1000) and the yaw matrix player+0x40, the ride anchor player+0x34c = (pos.x, ground height - cfg+8,
// pos.z), the player position = anchor - (seat offset player+0x358 turned by the matrix), velocities cleared; the
// component remembers the anchor (s+0x5e4, y relative to s+0x5f0) and enters its state object s+0x314.
extern "C" void fn_8014DCC8(Swim* s, Vec3f* pos, float ang)
{
    s->pl->yaw = WrapPi(ang);
    SetRotY(s->pl->rot, s->pl->yaw);
    s->pl->pos = *pos;
    s->pl->Moved();
    PORT_TEMP0(F32, h);
    s->pl->surface->Get(&h);
    s->pl->feet.Set(pos->x, h - s->cfg->f8, pos->z);
    s->pl->Place();
    Zero(s->pl->vel);
    Zero(s->pl->angVel);
    Vec3f& a = s->anchor;
    a = s->pl->feet;
    a.y = h - s->depth;
    s->f5bc = 0;
    s->cur = (State*)s->ride;
    s->cur->Enter(&s->pl->feet, ang);
}
