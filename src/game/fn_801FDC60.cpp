// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=1,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=0,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=1,0x92000088=0,0x9200002c=0x00000000,0x9200009c=0,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=1,0x9200002c=0xbf800000,0x9200009c=1,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=1,0x9200002c=0x3f800000,0x9200009c=0,0x92000038=0x3f000000,0x9200003c=0x00000000,0x92000040=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=1,0x92000038=0x00000000,0x9200003c=0x3f800000,0x92000040=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=1,0x92000038=0x40000000,0x9200003c=0x00000000,0x92000040=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=1,0x92000038=0xc0000000,0x9200003c=0x00000000,0x92000040=0x00000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct M44 {
    F32 m[16];
    M44() {}
    void Set(const Mtx33& r) {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Quat;
extern "C" {
void fn_8020F138(Quat* out);
void fn_8020F814(M44* m, Quat* out);
int fn_8020F15C(Quat* q);
}
struct Quat {
    F32 x, y, z, w;
    Quat() {}
    void Set(const Mtx33& r) { PORT_TEMP0(M44, t); t.Set(r); fn_8020F814(&t, this); }
    Quat SetIdentity() { fn_8020F138(this); return *this; }
    Quat Normalize() { fn_8020F15C(this); return *this; }
};
struct Mover {
    char pad[0x24];
    F32 top, target, speed, rate, decel;
    Vec3f dir, pos;
    Quat rot;
    F32 yaw;
    char pad64[0x80 - 0x64];
    S32 fixed, pingPong, face;
    S32 constant;
    char pad90[0x9c - 0x90];
    S32 forward;
};
extern "C" {
extern F32 lbl_80406F68;   // pi
int fn_8020D3A0(Mtx33*, Vec3f*, int, int, int);   // orientation with an axis along the direction
float fn_8018C24C(float, float);                  // atan2f
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Rotation (+0x50) and yaw (+0x60) from the direction; identity when the orientation is fixed.
extern "C" void fn_801FDC60(Mover* o)
{
    if (o->fixed || o->constant) {
        Quat q;
        o->rot = q.SetIdentity();
        o->yaw = 0.0f;
        return;
    }
    Vec3f v = o->dir;
    if (o->face && o->speed < 0.0f) v *= -1.0f;
    if (!o->forward) v *= -1.0f;
    Mtx33 m;
    fn_8020D3A0(&m, &v, 2, 1, 1);
    Quat q;
    q.Set(m);
    o->rot = q.Normalize();
    o->yaw = Yaw(v);
}
