#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_8018D424(float);   // sinf
extern "C" float fn_8018D25C(float);   // cosf
// 3x3 matrix, row vectors (v * M).
struct M33 {
    F32 m[9];
    M33() {}
    void SetZero() { m[0] = 0.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 0.0f; m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 0.0f; }
    void SetRotZ(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        SetZero();
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    M33 operator*(const M33& r) const {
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
        return t;
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct M44 {
    F32 m[16];
    M44() {}
    void Set(const M33& r) {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[15] = 1.0f;
    }
    void SetPos(const Vec3f& p) { m[12] = p.x; m[13] = p.y; m[14] = p.z; }
};
struct Wheel {
    char p0[0x4c];
    Vec3f pos;                      // +0x4c
    M33 rot;                        // +0x58
    char p7c[0x98 - 0x7c];
    F32 steer;                      // +0x98
    char p9c[0x13c - 0x9c];
    F32 radius;                     // +0x13c
    char p140[0x884 - 0x140];
    M33 spin;                       // +0x884
    const Vec3f& Pos() const { return pos; }
    const M33& Rot() const { return rot; }
    float Steer() const { return steer; }
    float Radius() const { return radius; }
};
struct WheelSlot { GP(char) inst; Wheel w; };           // 0x8ac bytes
struct Axle { F32 width; F32 f4; WheelSlot side[2]; };  // 0x1160 bytes
struct Cart {
    char p0[0x590];
    M33 orient;                     // +0x590
    Vec3f center;                   // +0x5b4
    Axle axle[2];                   // +0x5c0
    char p2880[0x2bb8 - 0x2880];
    S32 dirty;                      // +0x2bb8
};
extern "C" {
void fn_801AFCF0(Cart*);
void fn_800ED93C(Wheel*);
void fn_802AEC24(char* inst, M44*);     // set the world matrix
}
// Pose of a cart's four wheels (2 axles x 2 sides): each wheel turns about z by its steering angle (mirrored on the
// second side), then by its spin and suspension matrices and the body orientation. Its position is the suspension's up
// axis times (axle width + wheel radius) from the mount, relative to the cart centre, in body space. The pose goes to
// the wheel's render instance.
extern "C" void fn_800E5700(Cart* s)
{
    fn_801AFCF0(s);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            fn_800ED93C(&s->axle[i].side[j].w);
            float ang;
            if (j == 0) ang = s->axle[i].side[j].w.Steer();
            else ang = -s->axle[i].side[j].w.Steer();
            PORT_TEMP0(M44, W);
            Vec3f v;
            M33 R;
            R.SetRotZ(ang);
            v = s->axle[i].side[j].w.Rot().Up();
            v *= s->axle[i].width + s->axle[i].side[j].w.Radius();
            v += s->axle[i].side[j].w.Pos();
            W.Set(R * s->axle[i].side[j].w.spin * s->axle[i].side[j].w.Rot() * s->orient);
            W.SetPos((v - s->center) * s->orient);
            fn_802AEC24(s->axle[i].side[j].inst, &W);
        }
    }
    if (s->dirty) s->dirty = 0;
}
