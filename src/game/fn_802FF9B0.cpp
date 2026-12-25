#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
};
inline Vec3f operator*(const Vec3f& v, const Mtx44& M) { return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12], v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13], v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]); }
struct Hit { Vec2f pos; F32 time;
 void SetPos(const Vec3f& r) { float u = r.x, w = r.z; pos.x = u; pos.y = w; }
};
struct Water { char pad[0xf0]; Hit hits[3]; char pad114[0x154 - 0x114]; F32 time; char pad158[0x1fc - 0x158]; Mtx44 inv; const Mtx44& Inv() const { return inv; } };
extern "C" void fn_802FF9B0(Water* o, const Vec3f& p) {
    int best = 0;
    for (int i = 1; i <= 2; i++) if (o->hits[i].time < o->hits[best].time) best = i;
    Vec3f t = p * o->Inv();
    o->hits[best].SetPos(t);
    o->hits[best].time = o->time;
}
