#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct VO { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int Q(); };
extern "C" {
extern const F32 lbl_8037CBD4[];
extern const F32 lbl_8037CBD8[];
extern const F32 lbl_8037CBDC[];
Vec3f fn_801E5030(void*, float);
float fn_801F85D8(void*);
void fn_80206C10(void*, float);
void fn_801F9CA8(void*);
void fn_801B69C4(void*, float, float, void*, void*);
void fn_801E2C4C(void*, float);
}
extern "C" void fn_801E580C(char* o, float dt)
{
    if (F(int, o, 0x250) == 0)
        return;
    float zero = lbl_8037CBD4[0];
    Vec3f v(zero, zero, zero);
    if (F(int, o, 0x4f8)) {
        Vec3f t = fn_801E5030(o, dt);
        Vec3f s = v + t;
        v = s;
    }
    v.y = F(float, o, 0x534);
    float up = fn_801F85D8(o);
    if (up > zero)
        v.y = v.y + up;
    if (F(float, o, 0x58c) > zero) {
        char* g = o + 0x4cc;
        if (F(float, g, 4) < lbl_8037CBD8[0]) {
            float k = lbl_8037CBDC[0];
            Vec3f t(F(float, o, 0x4cc) * k, F(float, g, 4) * k, F(float, g, 8) * k);
            Vec3f s = v + t;
            v = s;
        }
    }
    fn_80206C10(o, dt);
    char* q = o + 0x538;
    if (F(int, o, 0x538)) {
        if (F(int, o, 0x520))
            fn_801F9CA8(o);
        fn_801B69C4(q, zero, dt, o + 0x34, o + 0x64);
    } else if (F(int, o, 0x594) == 0) {
        if (F(int, o, 0x4f0) && F(int, o, 0x500)) {
            float k = -F(float, o, 0x530);
            v.x = k * F(float, o, 0x4cc) + v.x;
            v.z = k * F(float, o, 0x4d4) + v.z;
        }
        int flag = 0;
        if (!((VO*)(o))->Q())
            flag = (F(int, o, 0x3b8) == 0);
        if (flag) {
            Vec3f w(v.x * dt, v.y * dt, v.z * dt);
            Vec3f s(F(float, o, 0x4cc) + w.x, F(float, o, 0x4d0) + w.y, F(float, o, 0x4d4) + w.z);
            F(Vec3f, o, 0x64) = s;
        }
        fn_801E2C4C(o, dt);
    }
    if (F(int, o, 0x270) == 0) {
        Vec3f u = F(Vec3f, o, 0x288);
        Vec3f r = u * F(Mtx33, o, 0x40);
        Vec3f s(r.x + F(float, o, 0x34), r.y + F(float, o, 0x38), r.z + F(float, o, 0x3c));
        F(Vec3f, o, 0x27c) = s;
    }
}
