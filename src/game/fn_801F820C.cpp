#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim {
    char pad[0x14];
    virtual void s0();
    virtual Vec3f Q1(float);
    virtual Vec3f Q2(float);
    virtual float Q3(Vec3f);
    virtual void s4();
    virtual float Q5(Vec3f);
};
extern "C" {
extern const F32 lbl_8037CD7C[];
extern const F32 lbl_8037CD80[];
extern const F32 lbl_8037CD84[];
extern const F32 lbl_8037CD88[];
extern const F32 lbl_8037CD8C[];
extern const F32 lbl_8037CD90[];
extern const F32 lbl_8037CD94[];
extern const F32 lbl_80406F68[];
extern const F32 lbl_80406F6C[];
extern const F32 lbl_80406F70[];
float fn_8018C24C(float, float);
void fn_80205D20(void*, float, float, float, float);
void fn_801E8AE8(void*, float);
}
static inline float Atan2(float x, float z)
{
    float zero = lbl_8037CD80[0];
    if (z == zero) {
        if (x == zero)
            return zero;
        if (x > zero)
            return lbl_80406F68[0] * lbl_8037CD84[0];
        return -lbl_80406F68[0] * lbl_8037CD84[0];
    }
    return fn_8018C24C(x, z);
}
extern "C" void fn_801F820C(char* o, int mode, S32* out1, S32* out2, float dt)
{
    Anim* anim = F(Anim*, o, 0x410);
    *out1 = 0;
    *out2 = 1;
    if (!anim)
        return;
    if (F(int, o, 0x4b0))
        return;
    Vec3f p = F(Vec3f, o, 0x34);
    float f29 = anim->Q3(p);
    float lim = lbl_8037CD7C[0] - anim->Q5(p);
    float zero = lbl_8037CD80[0];
    if (!(lim > zero))
        lim = zero;
    Vec3f v;
    v = anim->Q2(f29);
    float ang = Atan2(v.x, v.z);
    Vec3f np;
    int flag;
    int goDown = 0;
    if (mode == 2)
        goDown = 1;
    else {
        float da = ang - F(float, o, 0x2a4);
        if (da > lbl_8037CD88[0] || da < lbl_8037CD8C[0])
            da = zero;
        float pi = lbl_80406F68[0];
        if (da < -pi) {
            do {
                da += lbl_80406F6C[0];
            } while (da < -pi);
        }
        if (da > pi) {
            do {
                da -= lbl_80406F6C[0];
            } while (da > pi);
        }
        if (__builtin_fabs(da) > lbl_80406F70[0] && mode != 1)
            goDown = 1;
    }
    if (goDown) {
        np = anim->Q1(f29 - lim);
        flag = 1;
    } else {
        np = anim->Q1(f29 + lim);
        flag = 0;
    }
    *out1 = flag;
    if (!(anim->Q5(p) < lbl_8037CD90[0])) {
        float a2 = Atan2(np.x - p.x, np.z - p.z);
        fn_80205D20(o, a2, lbl_8037CD94[0], zero, zero);
        fn_801E8AE8(o, dt);
        *out2 = 0;
    } else {
        F(float, o, 0x428) = f29;
        *out2 = 1;
    }
}
