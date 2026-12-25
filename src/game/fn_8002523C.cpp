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

// Script (group, bits): set flag bits (+0x10c) on every group member.
extern "C" void EnemyGroup__RequestDeathEvent(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int bits = ts_PopInt(a, b);
    Group* g = fn_800B6220(id);
    if (g) {

        for (int i = 0; i < g->ring.Count(); i++) F(int, g->ring.Get(i).obj, 0x10c) |= bits;
    }
}
