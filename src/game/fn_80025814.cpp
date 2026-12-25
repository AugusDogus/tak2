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
extern "C" void fn_80025814(char* a, void* b) {
    int all = 1;
    Group* g = fn_800B6220(fn_802AB650(a, b));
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
    fn_802AB564(a, b, all);
}
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000,0x92620828=7,0x9262092c=7,0x92621828=7,0x9262192c=7,0x92620824=2,0x92620928=5,0x92621824=2,0x92621928=3
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000,0x92620828=7,0x9262092c=7,0x92621828=7,0x9262192c=7,0x92620824=2,0x92620928=5,0x92621824=1,0x92621928=3
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000,0x92620828=7,0x9262092c=7,0x92621828=7,0x9262192c=7,0x92620824=1,0x92620928=5,0x92621824=2,0x92621928=5
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000,0x92620828=7,0x9262092c=7,0x92621828=7,0x9262192c=7,0x92610018=0,0x92620824=2,0x92620928=5
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000,0x92620828=7,0x9262092c=7,0x92621828=7,0x9262192c=7,0x92600008=0
// ppcdiff-run: PPC_RET=fn_800B6220=0
