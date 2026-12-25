#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
}
struct Obj { char p0[0x34]; Vec3f pos; };
struct RingEnt { GP(char) obj; char pad[0x14]; };
struct Ring {
    GP(RingEnt) data;
    S32 count;
    int Count() const { return count; }
    int Wrap(int k) const {
        int c = count;
        while (k < 0) k += c;
        while (k >= c) k -= c;
        return k;
    }
    RingEnt& Get(int i) const { i = Wrap(i); return data[i]; }
};
struct Group { S32 pad; Ring ring; };
extern "C" Group* fn_800B6220(int);   // find group by id

// Script (group, dx, dy, dz): move every group member by (dx, dy, dz).
extern "C" void fn_800258E8(char* a, void* b) {
    int id = fn_802AB650(a, b);
    Vec3f d(fn_802AB6B8(a, b), fn_802AB6B8(a, b), fn_802AB6B8(a, b));
    Group* g = fn_800B6220(id);
    if (g) {
        int n = g->ring.Count();
        for (int i = 0; i < n; i++) {
            char* o = g->ring.Get(i).obj;
            if (o) ((Obj*)o)->pos += d;
        }
    }
}
