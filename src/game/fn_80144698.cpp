#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80363190[];
#define VEC_ONE lbl_80363190[0]
#include "math/vec.h"
extern "C" {
extern F32 lbl_80363194[];
void fn_802417A4(char*, int, Vec3f*);  // out a3=3
void fn_80242708(char*, Vec3f*, Vec3f*, S32*, F32*);  // in a2=3 out a3=3 a5=1
float fn_8018D424(float);
float fn_8018D25C(float);
}

static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }

// Follow-camera orientation along a path: takes the path tangent at the current segment (+0x64),
// finds the closest segment/point (fn_80242708) for the next one (+0x68), then rebuilds the
// camera basis (rows at cam+0x40: side, tangent, up) from the tangent and the camera pitch
// (cam+0x36c) and places the camera (cam+0x34) at the path point minus the offset (+0x1c) carried
// through the new basis.
extern "C" void fn_80144698(char* p) {
    Vec3f tan;
    Vec3f v28;
    Vec3f v38;
    Vec3f d;
    float dist;
    char* path = F(char*, p, 0x7c) + 0x40c;
    fn_802417A4(path, F(short, p, 0x64), &tan);
    tan = Neg(tan);
    path = F(char*, p, 0x7c) + 0x40c;
    int idx = F(short, p, 0x64);
    v28 = tan * F(float, p, 0x70);
    d = *(Vec3f*)(F(char*, path, 0xc) + (idx - 1) * 0x34 + 0x28) - v28;
    Vec3f* q = (Vec3f*)(p + 0x1c);
    if (idx < F(int, path, 8) - 1) {
        Vec3f diff = *(Vec3f*)(p + 0x2c) - *q;
        v28 = d + diff * *(Mtx33*)(F(char*, p, 0) + 0x40);
        fn_80242708(path, &v28, &v38, &F(int, p, 0x68), &dist);
        if (F(int, p, 0x68) > F(short, p, 0x64)) {
            Vec3f t = d - v38;
            v38 = t;
            float l = t.Length();
            if (!IsZero(l, VEC_ONE)) {
                t *= VEC_ONE / l;
                v38 = t;
                tan = v38;
            }
        } else {
            F(int, p, 0x68) = F(short, p, 0x64);
        }
    } else {
        F(int, p, 0x68) = idx;
    }
    char* cam = F(char*, p, 0);
    float s = fn_8018D424(F(float, cam, 0x36c));
    float c = fn_8018D25C(F(float, cam, 0x36c));
    v28.x = s;
    v28.y = lbl_80363194[0];
    v28.z = c;
    if (tan.y < lbl_80363194[0]) v28 = Neg(v28);
    v38 = Vec3f(v28.x * tan.y, -v28.x * tan.x - v28.z * tan.z, v28.z * tan.y);
    {
        float l = v38.Length();
        v38 = v38 * (VEC_ONE / l);
    }
    if (!(v38.x * v28.x + v38.y * v28.y + v38.z * v28.z >= lbl_80363194[0])) v38 = Neg(v38);
    Vec3f w(tan.y * v38.z - v38.y * tan.z, v38.x * tan.z - tan.x * v38.z, tan.x * v38.y - v38.x * tan.y);
    *(Vec3f*)(cam + 0x40) = w;
    *(Vec3f*)(cam + 0x4c) = tan;
    *(Vec3f*)(cam + 0x58) = v38;
    Vec3f r = *q * *(Mtx33*)(cam + 0x40);
    *(Vec3f*)(cam + 0x34) = d - r;
}
