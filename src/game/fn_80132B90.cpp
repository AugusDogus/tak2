// ppcdiff_c: frange=2
#include "port/types.h"
#include "math/vec.h"
struct Player { char p0[0x64]; Vec3f vel; char p70[0x2d4 - 0x70]; F32 gravity; char p2d8[0x3a4 - 0x2d8]; Vec3f oldVel; };
struct State {
    GP(Player) pl; char p4[0x128 - 4]; char surf[0x2808 - 0x128]; S32 sliding; char p280c[0x2860 - 0x280c];
    S32 surface; char p2864[4]; Vec3f pos; char p2874[0x28b0 - 0x2874]; Vec3f push;
};
extern "C" {
void fn_80140F9C(char*, int, F32*, F32*);   // friction and limit of a surface
}
// Resolve the player's motion for this step: blend the requested motion B/C with gravity over dt,
// slide it along the surface normal A (friction/limit from fn_80140F9C) and return the move in out.
extern "C" void fn_80132B90(State* s, float dt, Vec3f* A, Vec3f* B, Vec3f* C, Vec3f* out)
{
    float half = dt * 0.5f;
    Vec3f sc = (s->push + *B) * half;
    Vec3f v(0.0f, s->pl->gravity, 0.0f);
    float dt2 = dt * dt;
    if (!IsZero(dt2, 2.0f))
        v += (*C + sc - s->pos - s->pl->oldVel * dt) * (2.0f / dt2);
    float n = (v * *A).Ref().Sum();
    if (!(n > 0.0f)) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    } else {
        PORT_TEMP0(F32, a0);
        PORT_TEMP0(F32, a4);
        fn_80140F9C(s->surf, s->surface, &a0, &a4);
        Vec3f u = *A * n;
        Vec3f r = v - u;
        float len = r.Length();
        if (!(len <= a0 * n)) {
            if (!IsZero(len, n)) {
                r *= a4 * (n / len);
                v = u + r;
            }
        }
    }
    if (!(v.y <= 0.0f)) v.y = -s->pl->gravity;
    else v.y = v.y - s->pl->gravity;
    v *= dt * 0.5f;
    Vec3f sp = v + s->pl->oldVel;
    if (s->sliding) {
        v.x *= 0.1f;
        v.z *= 0.1f;
    }
    s->pl->vel = v + sp;
    *out = sp * dt;
}
