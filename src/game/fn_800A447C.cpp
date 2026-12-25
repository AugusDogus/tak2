#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_8018D424(float);   // sinf
extern "C" float fn_8018D25C(float);   // cosf
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33& Ref() { return *this; }
    void SetRotX(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
};
// m = m * rotation about Y
static inline void RotateY(M33& m, float a)
{
    M33 t;
    t.Ref().SetRotY(a);
    m.Mul(t);
}
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
// One end of a dangling prop. Every F32 pair holds the values of the two sides.
struct Joint {
    Vec3f a, b, c, d;
    F32 swingRest[2], twistRest[2];
    F32 swing[2], swingVel[2], twist[2], twistVel[2];
    F32 swingGoal[2], twistGoal[2];
    F32 oldSwing[2], oldSwingVel[2], oldTwist[2], oldTwistVel[2];
};
struct Dangle {
    char p0[0x448];
    Joint joints[2];
    F32 sway;
};
// Places the free end of one side of a joint: the arm's length along z is turned by the side's swing and the body's
// sway and added to the fixed end; side 0 runs from a to b, side 1 backwards from d to c.
extern "C" void fn_800A447C(Dangle* o, Joint* j, int side)
{
    M33 rot;
    rot.SetRotX(j->swing[side]);
    if (side == 0) {
        float sway = o->sway;
        if (sway != 0.0f) {
            RotateY(rot, sway);
        }
        Vec3f v(0.0f, 0.0f, j->twist[side]);
        v = v * rot;
        j->b = j->a + v;
    } else {
        float sway = o->sway;
        if (sway != 0.0f) {
            RotateY(rot, -sway);
        }
        Vec3f v(0.0f, 0.0f, -j->twist[side]);
        v = v * rot;
        j->c = j->d + v;
    }
}
