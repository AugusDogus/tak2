#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct Elem;
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g)
    {
        data = PORT_NEW_ARR(T, c);
        count = 0;
        cap = c;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
};
struct RingRef {
    GP(Array<GP(Elem)>) r;
    S32 owns;
    RingRef(int c, int g, int own = 1) { r = new Array<GP(Elem)>(c, g); owns = own; }
};
struct Frame {
    S32 type;
    Vec3f a, b;
    F32 c;
    GP(Mtx33) prot;
    GP(Vec3f) ppos;
    Mtx33 rot;
    Vec3f pos;
    Frame() { type = 2; prot = &rot; ppos = &pos; }
};
struct Hit { F32 x, z, t; Hit() {} };
struct Water {
    RingRef texs;           // +0x00
    char pad8[0x10 - 0x8];
    RingRef mats;           // +0x10
    Frame cur, prev;        // +0x18, +0x70
    char padc8[0xe0 - 0xc8];
    RingRef waves;          // +0xe0
    F32 fe8, fec;
    Hit hits[3];            // +0xf0
    char pad114[0x138 - 0x114];
    F32 level, target, rate;
    RingRef anims;          // +0x144
    char pad14c[0x154 - 0x14c];
    F32 time;
    char pad158[0x294 - 0x158];
    GP(char) ripples;
    char pad298[0x2cc - 0x298];
    GP(char) name;
    Water() : texs(8, 8), mats(10, 1), waves(4, 4), anims(1, 1, 0) {}
};
extern "C" Water* fn_802FCAD8(Water* o) {
    new (o) Water;
    o->fe8 = 0.0f;
    o->fec = 0.0f;
    o->ripples = 0;
    o->level = o->target = o->rate = 0.0f;
    o->time = 0.0f;
    o->name = 0;
    return o;
}
