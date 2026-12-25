// ppcdiff-run: --sane PPC_POKE=a1+0x6390=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0x3f490fdb
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0x3f800000,0x9220003c=0x3f000000,0x92210034=0,0x92210038=0,0x9221003c=0x3f000000,0x9200036c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x40000000,0x92200038=0,0x9220003c=0x3f000000,0x92210034=0x3f000000,0x92210038=0,0x9221003c=0,0x9200036c=0x40490fdb
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0,0x92200038=0,0x9220003c=0,0x92210034=0xbf000000,0x92210038=0,0x9221003c=0,0x9200036c=0xbfc90fdb
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0x44fa0000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0x41200000,0x92210034=0x3f000000,0x92210038=0,0x9221003c=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0xc1200000,0x922101fc=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92006390=4,0x9200637c=0
// ppcdiff-plain: off the nearby-object count is random; the runs build a two-object list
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
float fn_8018C24C(float, float);         // atan2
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
    return fn_8018C24C(x, z);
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
