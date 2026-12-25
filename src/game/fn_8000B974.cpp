#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId kClass_Simple[];
extern F32 lbl_80406F68, lbl_80406F88;
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
float atan2f(float, float);
float sinf(float);
}
static inline int IsA(char* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (!(y <= z)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float LenXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
static inline float X(const Vec3f& d) { return d.x; }
static inline float Z(const Vec3f& d) { return d.z; }
static inline float Y(const Vec3f& d) { return d.y; }
static inline const Vec3f& Rot(char* o) { return F(Vec3f, o, 0x2a0); }
// Unary minus written back, returning by value like the other compound operators.
static inline Vec3f Negate(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); return v; }

// Script: is arg0 one of the creature types; plus pitch/yaw to face along -(arg1's direction)
// (keeps the current yaw when that direction points too far down). Defaults: current pitch/yaw.
extern "C" void Flea__Collided(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    int isType = 0;
    char* src = ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    if (o && IsA(o, kClass_Simple)) {
        switch (F(int, o, 0x1fc)) {
        case 0x14: case 0x15: case 0x1a: case 0x1b: case 0x27: case 0x28: case 0x29:
            isType = 1;
        }
    }
    float pitch = Rot(self).x;
    float yaw = Rot(self).y;
    if (!o) {
        Vec3f v = *F(Vec3f*, src, 0x4);
        Negate(v);
        pitch = Atan2(-Y(v), LenXZ(v));
        yaw = Atan2(X(v), Z(v));
        if (!(Y(v) >= sinf(lbl_80406F88 * -60.0f))) yaw = Rot(self).y;
    }
    ts_PushInt(a, b, isType);
    ts_PushFloat(a, b, pitch);
    ts_PushFloat(a, b, yaw);
}
