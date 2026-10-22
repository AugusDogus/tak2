#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8023AF58(void*, float);

int fn_800D8010(void*, int);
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

// Script (group): push fn_800D8010(group, 2), or 0.
extern "C" void fn_800251E0(char* a, void* b) {
    int r = 0;
    Group* g = fn_800B6220(fn_802AB650(a, b));
    if (g) r = fn_800D8010(g, 2);
    fn_802AB564(a, b, r);
}
