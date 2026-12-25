#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <new>
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned int);
inline void* operator new(unsigned int, void* p) { return p; }
#endif
extern "C" {
extern char lbl_803671C0[], lbl_803671A0[], lbl_803670D0[], lbl_80367268[];   // vtables of the swarm class and its bases
int CMover__ctor(void*);                   // base constructor
}
struct Mote {               // one particle: effect handle, position, the point it is tied to, velocity
    GP(char) fx;
    F32 f04[9];
    F32 f28, leash;
};
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    void Clear() {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
    Array(int n, int clear = 0) {
        data = PORT_NEW_ARR(T, n);
        cap = n;
        grow = n;
        clearOnFree = clear;
        Clear();
        f14 = clear;
    }
};
struct Base {
    char p0[0x30];
    GP(char) vt30;
    char p34[0x190 - 0x34];
    GP(char) vt190;
    char p194[0x1ac - 0x194];
    GP(char) vt1ac;
    char p1b0[0x4ac - 0x1b0];
    GP(char) vt4ac;
    char p4b0[0x5cc - 0x4b0];
    Base() { CMover__ctor(this); vt190 = lbl_803671C0; vt1ac = lbl_803671A0; vt4ac = lbl_803670D0; vt30 = lbl_80367268; }
};
// The particle swarm: room for 8 particles, at most 35 of them within 2 units.
struct Swarm : Base {
    Array<Mote> list;
    S32 max;
    F32 spread;
    Swarm() : list(8) {}
};
// Constructor of the swarm. Its body stands here because an inlined 2.0f is loaded later.
extern "C" Swarm* fn_800B162C(void* p)
{
    Swarm* s = new (p) Swarm;
    s->list.Clear();
    s->max = 35;
    s->spread = 2.0f;
    return s;
}
