#include "port/types.h"
#include "math/vec.h"
struct TypeId { S32 value, mask; };
struct Object {
    S32 type;
    char pad4[0x34 - 4];
    Vec3f pos;                           // +0x34
    char pad40[0x1fc - 0x40];
    const Vec3f& Pos() const { return pos; }
    S32 kind;                            // +0x1fc
};
template <class T> struct Array {
    GP(T) data;
    S32 count;
    T& operator[](int i) { return data[i]; }
    int Count() const { return count; }
};
struct Player : Object {
    char pad200[0x36c - 0x200];
    F32 yaw;                             // +0x36c
    char pad370[0x6378 - 0x370];
    Array<GP(Object)> nearby;            // +0x6378
    char pad6380[0x6390 - 0x6380];
    U32 flags;                           // +0x6390
};
inline float Y(const Vec3f& v) { return v.y; }
inline float Z(const Vec3f& v) { return v.z; }
extern "C" {
extern TypeId lbl_803C5E7C[];            // class id / mask
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees to radians
float atan2f(float, float);         // atan2
}
static inline float Rad(float a) { return a * lbl_80406F88; }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
// With flag 4 of +0x6390 set, find among the player's nearby objects (+0x6378, count +0x637c) one of class
// lbl_803C5E7C and type 0xba that is within 0.25 in height, within 1 horizontally and within 45 degrees of the
// player's facing (+0x36c). Returns it or 0.
extern "C" Object* fn_8015C2BC(Player* pl)
{
    if (!(pl->flags & 4)) return 0;
    int n = pl->nearby.Count();
    for (int i = 0; i < n; i++) {
        Object* o = pl->nearby[i];
        if ((o->type & lbl_803C5E7C->mask) == lbl_803C5E7C->value && o->kind == 0xba) {
            Vec3f d = o->pos - pl->Pos();
            if (__builtin_fabsf(Y(d)) > 0.25f) continue;
            if (d.x * d.x + Z(d) * Z(d) > 1.0f) continue;
            float a = WrapPi(pl->yaw - Atan2(d.x, Z(d)));
            if (__builtin_fabsf(a) <= Rad(45.0f)) return o;
        }
    }
    return 0;
}
