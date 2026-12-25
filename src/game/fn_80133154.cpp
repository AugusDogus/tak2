#include "math/plain_calls.h"
#include "port/types.h"
#include "math/vec.h"
struct Vec3 : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Player {
    char p0[0x64];
    Vec3f vel;
    char p70[0x304];
    Vec3f pos;
    char p380[0x24];
    Vec3f oldVel;
    char p3b0[0x4720];
    char slide[4];
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct State { GP(Player) pl; };
extern "C" {
void fn_801333F8(State*, float, float, Vec3f*, Vec3f*);       // horizontal part of a move step
void fn_801334E0(State*, F32* dy, F32* vy, F32* g, float t);   // vertical part: fall for t
int fn_8014F9D4(Vec3f* p, F32* outY, S32* outId, Vec3f* col, float y1, float y2);   // ground height
int fn_80150430(char*, Vec3f* vel, float dt, Vec3f* out, Vec3f* body, int mode);    // slide move
}
// Air move step of a player component (s; *s = player): the vertical part (fn_801334E0) gives the drop and the new
// vertical speed; when the ground (probed below player+0x374) is higher than the new height, the player first falls
// exactly to it (time from the quadratic of the start speed player+0x3a8 and gravity), moves horizontally for that
// time, and slides along the ground for the rest (fn_80150430); otherwise the plain horizontal step is used.
extern "C" void fn_80133154(State* s, Vec3f* out, float dt, float k)
{
    F32 dy, vy, g;
    vy = s->pl->vel.y;
    fn_801334E0(s, &dy, &vy, &g, dt);
    out->y = dy;
    s->pl->vel.y = vy;
    F32 ground;
    S32 id;
    if (fn_8014F9D4(&s->pl->pos, &ground, &id, 0, -200000.0f, 200000.0f)) {
        if (!(ground <= s->pl->pos.Ref().y + out->y)) {
            Vec3 off;
            off.Zero();
            Vec3f vel = s->pl->oldVel;
            float rem = dt;
            if (!(s->pl->pos.Ref().y <= ground)) {
                float v0 = s->pl->oldVel.Ref().y;
                float t = -v0 - sqrtf(v0 * v0 - 2.0f * g * (s->pl->pos.Ref().y - ground));
                if (IsZero(g, t)) t = (s->pl->pos.y - ground) / s->pl->oldVel.y;
                else t = t / g;
                dy = off.Ref().y;
                vy = vel.y;
                fn_801334E0(s, &dy, &vy, &g, t);
                SetY(off, dy);
                vel.y = vy;
                fn_801333F8(s, t, k, &off, &vel);
                rem = dt - t;
            }
            Vec3f res;
            if (fn_80150430(s->pl->slide, &vel, rem, &res, &s->pl->vel, 0)) {
                *out = off + res;
                return;
            }
        }
    }
    fn_801333F8(s, dt, k, out, &s->pl->vel);
}
