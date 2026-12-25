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

// Script (group): 1 unless some member in mode 2 (+0x824) is not yet in state 5.
extern "C" void EnemyGroup__IsAllShamanDead(char* a, void* b) {
    int all = 1;
    Group* g = fn_800B6220(ts_PopInt(a, b));
    if (g) {
        int n = g->ring.Count();
        for (int i = 0; i < n; i++) {
            char* o = g->ring.Get(i).obj;
            if (o && F(int, o, 0x824) == 2 && F(int, o, 0x928) != 5) {
                all = 0;
                break;
            }
        }
    }
    ts_PushInt(a, b, all);
}
