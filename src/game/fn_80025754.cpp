#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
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

// Script (group): 1 if every member of the group is in state 5 (or there is no group).
extern "C" void EnemyGroup__IsAllDead(char* a, void* b) {
    int all = 1;
    Group* g = fn_800B6220(ts_PopInt(a, b));
    if (g) {
        int n = g->ring.Count();
        for (int i = 0; i < n; i++) {
            if (F(int, g->ring.Get(i).obj, 0x928) != 5) {
                all = 0;
                break;
            }
        }
    }
    ts_PushInt(a, b, all);
}
