#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037F808[], lbl_8037F80C[];
}
static inline Vec3f Xf(const Vec3f& v, const float* m)
{
    return Vec3f(v.x * m[0] + v.y * m[3] + v.z * m[6],
                 v.x * m[1] + v.y * m[4] + v.z * m[7],
                 v.x * m[2] + v.y * m[5] + v.z * m[8]);
}
extern "C" void fn_8022AE00(char* o)
{
    if (F(int, o, 0xb4) > 0) {
        Vec3f v[3];
        float z = lbl_8037F808[0];
        for (int k = 0; k < 3; k++) {
            v[k].x = z;
            v[k].y = z;
            v[k].z = z;
        }
        float K = lbl_8037F80C[0];
        for (int i = 0; i < F(int, o, 0xb4); i++) {
            unsigned f = F(unsigned, o + 0xb8, i * 4);
            int idx = (f & 8) ? 1 : 0;
            unsigned axis = (f >> 1) & 3;
            float* p = &v[idx].x;
            if (f & 1) {
                if (axis == 0)
                    p[0] = p[0] + K;
                else if (axis == 1)
                    p[1] = p[1] + K;
                else if (axis == 2)
                    p[2] = p[2] + K;
            } else {
                if (axis == 0)
                    p[0] = p[0] - K;
                else if (axis == 1)
                    p[1] = p[1] - K;
                else if (axis == 2)
                    p[2] = p[2] - K;
            }
        }
        Vec3f r = Xf(v[1], F(float*, F(char*, o, 0x1c), 0x20));
        Vec3f s = Xf(v[0], F(float*, F(char*, o, 0x18), 0x20));
        Vec3f d(r.x - s.x, r.y - s.y, r.z - s.z);
        F(Vec3f, o, 0x3b8) = d;
    } else {
        Vec3f* a = F(Vec3f*, F(char*, o, 0x18), 0x24);
        Vec3f* b = F(Vec3f*, F(char*, o, 0x1c), 0x24);
        Vec3f d(a->x - b->x, a->y - b->y, a->z - b->z);
        F(Vec3f, o, 0x3b8) = d;
    }
    F(unsigned, o, 0x20) = F(unsigned, o, 0x20) | 0x20;
}
