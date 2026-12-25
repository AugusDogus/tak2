#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float sinf(float);                // sinf
float cosf(float);                // cosf
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c;    r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s;    r.m[7] = 0.0f; r.m[8] = c;
}
struct Avatar {
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;       // 0x40
    Vec3f vel;       // 0x64
    Vec3f angVel;    // 0x70
    char p7c[0x2f0];
    F32 yaw;         // 0x36c
};
struct State { GP(Avatar) avatar; };
// Places the avatar at pos with heading yaw: an out-of-range yaw (beyond +-1000) is taken as 0, the angle wrapped to
// [-pi, pi], the rotation rebuilt as a yaw matrix, and the velocity and angular velocity cleared.
extern "C" void fn_80151944(State* s, Vec3f* pos, float yaw)
{
    if (yaw > 1000.0f || yaw < -1000.0f) yaw = 0.0f;
    while (yaw < -lbl_80406F68) yaw += lbl_80406F6C;
    while (yaw > lbl_80406F68) yaw -= lbl_80406F6C;
    s->avatar->yaw = yaw;
    SetRotY(s->avatar->rot, s->avatar->yaw);
    s->avatar->pos = *pos;
    s->avatar->vel.Set(0.0f, 0.0f, 0.0f);
    s->avatar->angVel.Set(0.0f, 0.0f, 0.0f);
}
