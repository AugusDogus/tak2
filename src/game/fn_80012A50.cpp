#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char gEvents[];             // message dispatcher
extern float lbl_80406F68, lbl_80406F6C;  // pi, 2pi
void CEventDispatcher_Send(void*, int, void*, void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
float atan2f(float, float);        // atan2f
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct FindMsg { Vec3f pos; F32 range; GP(char) found; };

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}

static inline void ReadVec(Vec3f* v, void* a, void* b) {
    v->x = ts_PopFloat(a, b);
    v->y = ts_PopFloat(a, b);
    v->z = ts_PopFloat(a, b);
}

static inline float Sane(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Script (x, y, z): find the nearest object (message 0x10000 from the script position) and
// return the signed angle from its facing to the point (x, z), wrapped to [-pi, pi].
// The found object is not null-checked, as in the original.
extern "C" void GetNearestAvatarAngleToPos(char* a, void* b) {
    Vec3f p;
    ReadVec(&p, a, b);
    FindMsg m;
    m.found = 0;
    m.range = 100000.0f;
    Vec3f v = ((ScriptPos*)(a + 0x10))->Pos();
    Vec3f* pv = &v;
    m.pos = *pv;
    CEventDispatcher_Send(gEvents, 0x10000, &m, F(void*, a, 0xc8), 0);
    char* o = m.found;
    *pv = ((Rot*)(o + 0x40))->Fwd();
    float yaw = Atan2(v.x, v.z);
    Vec3f* pp = &p;
    float d = Atan2(pp->x - F(float, o, 0x34), pp->z - F(float, o, 0x3c)) - yaw;
    ts_PushFloat(a, b, WrapPi(Sane(d)));
}
