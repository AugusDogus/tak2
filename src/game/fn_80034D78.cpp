#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Quat { F32 x, y, z, w; };
extern "C" {
extern GP(char) lbl_8040572C;             // spawn point table (0xe0-byte entries)
extern const F32 lbl_8034BAA0[];     // 0.0
extern const F32 lbl_8034BAA4[];     // 0.5
extern F32 lbl_80406F68;             // pi
float fn_8018CF54(float);              // sqrtf
float fn_8018C24C(float, float);       // atan2f
void fn_800386BC(char*, Vec3f*);       // set rotation from angles
int fn_8021467C(void*, int);
int fn_80038530(char*);
}
static inline float Atan2(float y, float x) {
    float z = lbl_8034BAA0[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8034BAA4[0];
        return -lbl_80406F68 * lbl_8034BAA4[0];
    }
    return fn_8018C24C(y, x);
}
struct Rot33 {
    F32 m[3][3];
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
};
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
#define ENTRY ((char*)(F(int, F(char*, p, 0x8), 0x64) * 0xe0 + (int)lbl_8040572C))

// Command type 4: place at the referenced spawn point, facing back along its direction.
extern "C" int fn_80034D78(char* p) {
    F(Vec3f, p, 0x68) = F(Vec3f, ENTRY, 0x40);
    Vec3f d = ((Rot33*)(ENTRY + 0x4c))->Fwd();
    Vec3f ang;
    Vec3f* pd = &d;
    *pd = Neg(*pd);
    ang = *pd;
    float y = -pd->y;
    ang.x = Atan2(y, fn_8018CF54(d.x * d.x + pd->z * pd->z));
    ang.y = Atan2(d.x, pd->z);
    ang.z = lbl_8034BAA0[0];
    fn_800386BC(p, &ang);
    F(int, p, 0x28) = 0;
    F(int, p, 0x34) = fn_8021467C(ENTRY + 0x70, 4);
    F(int, p, 0x30) = fn_8021467C(ENTRY + 0x70, 0xb);
    F(int, p, 0x38) = fn_8021467C(ENTRY + 0x70, 0xa);
    F(Vec3f, p, 0x90) = F(Vec3f, p, 0x68);
    F(Quat, p, 0x9c) = F(Quat, p, 0x74);
    F(Vec3f, p, 0xac) = ang;
    return fn_80038530(p);
}
