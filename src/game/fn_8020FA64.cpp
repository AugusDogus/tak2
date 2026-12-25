#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct Q { Vec3f v; F32 w; };
struct M44 {
    F32 m[16];
    void SetRot(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c; m[4] = d;
        m[3] = 0.0f;
        m[5] = e; m[6] = f; m[8] = g; m[9] = h; m[10] = i;
        m[15] = 1.0f;
        m[7] = 0.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
extern "C" int fn_8020F15C(Q*);
// Rotation matrix of a quaternion; identity when it has no length.
extern "C" void fn_8020FA64(Q* q, M44* o)
{
    if (!fn_8020F15C(q)) {
        o->SetIdentity();
        return;
    }
    float s = 2.0f / (LenSq(q->v) + q->w * q->w);
    Vec3f t = q->v * s;
    Vec3f w = t * q->w;
    Vec3f x = t * q->v.x;
    Vec3f y = t * q->v.y;
    o->SetRot(1.0f - (y.y + q->v.z * t.Ref().z), x.y + w.z, x.z - w.y,
              x.y - w.z, 1.0f - (x.x + q->v.z * t.Ref().z), y.z + w.x,
              x.z + w.y, y.z - w.x, 1.0f - (x.x + y.y));
}
