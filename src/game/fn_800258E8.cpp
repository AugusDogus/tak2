#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
}
struct RingEnt { GP(char) obj; char pad[0x14]; };
struct Ring {
    GP(RingEnt) data;
    S32 count;
    RingEnt& Get(int i) {
        while (i < 0) i += count;
        while (i >= count) i -= count;
        return data[i];
    }
};
struct Group { S32 pad; Ring ring; };
extern "C" Group* fn_800B6220(int);   // find group by id

// Script (group, dx, dy, dz): move every group member by (dx, dy, dz).
extern "C" void fn_800258E8(char* a, void* b) {
    int id = fn_802AB650(a, b);
    Vec3f d;
    Vec3f* pd = &d;
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    pd->Set(x, y, z);
    Group* g = fn_800B6220(id);
    if (g) {
        Ring* r = &g->ring;
        for (int i = 0; i < r->count; i++) {
            char* o = r->Get(i).obj;
            if (o) F(Vec3f, o, 0x34) += *pd;
        }
    }
}
