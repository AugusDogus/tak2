#include "port/types.h"
#include "math/vec.h"
struct Vec3 : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Player {
    char p0[0x64];
    Vec3f vel;
    char p70[0x264];
    F32 gravity;
    char p2d8[0xcc];
    Vec3f oldVel;
};
struct State {
    GP(Player) pl;
    char p4[0x2864];
    Vec3f pos;
    char p2874[0x3c];
    Vec3 speed;
};

// Free fall for t from the previous velocity: b gives the horizontal speed, out the step relative to the stored position.
extern "C" void fn_801335C4(State* p, float t, Vec3f* a, Vec3f* b, Vec3f* out)
{
    p->pl->vel.Set(b->x, -p->pl->gravity * t + p->pl->oldVel.y, b->z);
    float u = t * -0.5f;
    out->Set(a->x - p->pos.x, (p->pl->gravity * u + p->pl->oldVel.y) * t, a->z - p->pos.z);
    p->speed.Zero();
}
