#include "port/types.h"
// ppcdiff_c: frange=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
void fn_80140F9C(char*, int, F32*, F32*);   // out a3=1 a4=1
float fn_8018CF54(float);
}
#define G F(char*, p, 0)

// Resolve the player's motion for this step: blend the requested motion B/C with gravity over dt,
// slide it along the surface normal A (friction/limit from fn_80140F9C) and return the move in out.
extern "C" void fn_80132B90(char* p, float dt, Vec3f* A, Vec3f* B, Vec3f* C, Vec3f* out) {
    Vec3f sc;
    Vec3f v;
    v = F(Vec3f, p, 0x28b0) + *B;
    sc = v * (dt * 0.5f);
    v = Vec3f(0.0f, F(float, G, 0x2d4), 0.0f);
    float dt2 = dt * dt;
    if (!IsZero(dt2, 2.0f)) {
        float inv = 2.0f / dt2;
        Vec3f e = *C + sc;
        Vec3f f = e - F(Vec3f, p, 0x2868);
        Vec3f m = f - F(Vec3f, G, 0x3a4) * dt;
        Vec3f n = m * inv;
        v = v + n;
    }
    Vec3f t = v * *A;
    float s2 = t.Ref().Sum();
    if (!(s2 > 0.0f)) {
        v = Vec3f(0.0f, 0.0f, 0.0f);
    } else {
        float a0;
        float a4;
        fn_80140F9C(p + 0x128, F(int, p, 0x2860), &a0, &a4);
        Vec3f u = *A * s2;
        Vec3f r = v - u;
        float len = fn_8018CF54((r * r).Ref().Sum());
        if (len > a0 * s2) {
            if (!IsZero(len, s2)) {
                float inv2 = s2 / len;
                float k = a4 * inv2;
                r = r * k;
                v = u + r;
            }
        }
    }
    if (v.y > 0.0f) v.y = -F(float, G, 0x2d4);
    else v.y = v.y - F(float, G, 0x2d4);
    v = v * (dt * 0.5f);
    Vec3f sp = v + F(Vec3f, G, 0x3a4);
    if (F(int, p, 0x2808) != 0) {
        v.z = v.z * 0.1f;
        v.x = v.x * 0.1f;
    }
    F(Vec3f, G, 0x64) = v + sp;
    *out = sp * dt;
}
