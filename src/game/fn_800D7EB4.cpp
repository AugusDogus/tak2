#include "port/types.h"
#include "math/vec.h"
// The project's growable array (game/array.h) with its header cleared in layout order.
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    Array(int n) {
        data = PORT_NEW_ARR(T, n);
        count = 0;
        cap = n;
        grow = n;
        clearOnFree = 0;
        f14 = 0;
    }
};
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned int, void* p) { return p; }
#endif
struct Actor { GP(char) o; S32 w[5]; };   // 0x18
struct Goal { S32 w[5]; };                // 0x14
struct Cell { Vec3f a; S32 w[3]; };       // 0x18
struct Group {
    S32 id;                 // +0
    Array<Actor> actors;    // +4
    Vec3f points[4];        // +0x1c
    S32 used[4];            // +0x4c
    S32 pad5c[3];
    S32 on;                 // +0x68
    S32 pad6c;
    Cell cells[900];        // +0x70
    Array<Goal> goals;      // +0x54d0
    Array<Goal> targets;    // +0x54e8
    Group(int i) : actors(8), goals(8), targets(8) {
        id = i;
        on = 1;
        for (int k = 0; k < 4; k++) used[k] = 0;
    }
};
extern "C" Group* fn_800D7EB4(void* p, int id) { return new (p) Group(id); }
