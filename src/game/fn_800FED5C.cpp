#include "port/types.h"
#include "math/vec.h"
struct FollowCam {
    char p0[0x14];
    S32 flags;                           // bit 0: moving
    char p18[0x9c];
    S32 state;
    char pb8[0x14];
    F32 measured;
    char pd0[0x28];
    F32 farDist, dist, nearDist;
    char p104[0x40];
    F32 rest;
    char p148[8];
    F32 radius;
};
extern "C" {
int Camera__TryComputeHeadingBetweenXZPoints(void*, float x, float z, F32* ang);            // out a2=1   (heading in degrees from a point to (x, z))
int fn_800F905C(FollowCam*, Vec3f*, float, float, Vec3f*);     // in a2=3 out a3=3
void fn_800FED0C(FollowCam*, int);
void fn_800FED44(FollowCam*, float);
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);                // in a1=3 out a2=3   (direction of a heading in degrees)
}
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Rate from how far the measured distance is past the limit d: |(|d| - |m - d|) / d| * 1.6.
static inline float Rate(float m, float d) { return Fabs((Fabs(d) - Fabs(m - d)) / d) * 1.6f; }
// Boom distance step of a follower: dist is the current offset (nearDist = dist - 0.3 and farDist = dist + 0.7
// are kept beside it), rest the rest offset. pull != 0: pull in towards -0.8 at a rate from the measured offset;
// pull == 0: let out towards the rest offset, unless the swept point is blocked.
extern "C" void fn_800FED5C(FollowCam* s, float dt, int pull, Vec3f* pos, Vec3f* tgt)
{
    float k;
    if (pull) {
        if (!(s->dist >= -0.8f)) {
            fn_800FED0C(s, 1);
            if (!(s->measured <= s->rest * 0.75f)) {
                k = Rate(s->measured, s->rest);
                if (!(k >= 0.5f)) k = 0.5f;
                else if (!(k <= 1.6f)) k = 1.6f;
                fn_800FED44(s, 2.0f);
            } else {
                k = 1.6f;
                fn_800FED44(s, 6.0f);
            }
            s->flags |= 1;
            if (!(s->measured <= s->dist)) s->dist = s->measured;
            s->dist += k * dt;
            if (!(s->dist <= -0.8f)) s->dist = -0.8f;
        } else
            s->flags &= ~1;
    } else {
        if (!(s->dist <= s->rest)) {
            if (s->state & 8) {
                s->dist = s->rest;
                s->farDist = s->dist + 0.7f;
                s->nearDist = s->dist + -0.3f;
                s->flags &= ~1;
                return;
            }
            if (!(s->measured <= s->rest * 0.6f)) {
                k = Rate(s->measured, s->rest);
                if (!(k >= 1.0f)) k = 1.0f;
                else if (!(k <= 1.6f)) k = 1.6f;
            } else {
                k = 1.6f;
                fn_800FED44(s, 29.0f);
            }
            PORT_TEMP(Vec3f, p)(*pos);
            PORT_TEMP0(Vec3f, to);
            PORT_TEMP0(Vec3f, hit);
            PORT_TEMP0(F32, yaw);
            float step = k * dt;
            step = -step;
            Camera__TryComputeHeadingBetweenXZPoints(pos, tgt->x, tgt->z, &yaw);
            MathUtil__OffsetPointXZByAngle(yaw, step, &p, &to);
            to.y = pos->y;
            if (fn_800F905C(s, &to, s->radius, 4.0f, &hit) == 1)
                return;
            s->flags &= ~1;
            s->dist += step;
            if (!(s->dist >= s->rest)) s->dist = s->rest;
        } else
            s->flags &= ~1;
    }
    s->farDist = s->dist + 0.7f;
    s->nearDist = s->dist + -0.3f;
}
