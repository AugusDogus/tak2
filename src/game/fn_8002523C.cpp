#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8023AF58(void*, float);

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

// Script (group, bits): set flag bits (+0x10c) on every group member.
extern "C" void fn_8002523C(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int bits = fn_802AB650(a, b);
    Group* g = fn_800B6220(id);
    if (g) {
        Ring* r = &g->ring;
        for (int i = 0; i < r->count; i++) F(int, r->Get(i).obj, 0x10c) |= bits;
    }
}
