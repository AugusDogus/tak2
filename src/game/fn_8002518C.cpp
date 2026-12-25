#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void CActor_MarkForDeath(void*, float);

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

// Script (group): push the group's member count, or 0.
extern "C" void EnemyGroup__GetCount(char* a, void* b) {
    int r = 0;
    Group* g = fn_800B6220(ts_PopInt(a, b));
    if (g) r = g->ring.count;
    ts_PushInt(a, b, r);
}
