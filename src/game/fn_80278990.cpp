#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5 PPC_POKE=0x92000018=0x92100000,0x9200001c=3,0x92000028=1,0x92000004=3,0x92100000=5,0x92100004=6,0x92100008=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5 PPC_POKE=0x92000018=0x92100000,0x9200001c=2,0x92000028=0,0x92000004=2,0x92100000=6,0x92100004=5
// ppcdiff-coverage: the i < 0 and i >= count branches of Remove are dead here (i runs over [0, count))
extern "C" void* memmove(void*, const void*, unsigned);
extern "C" void* memset(void*, int, unsigned);
struct Arr {
    GP(S32) data;
    S32 count, a8, ac;
    S32 clear;
    void Remove(int i) {
        if (i < 0) i = count - 1;
        else { int t2 = i >= count; if (t2) return; }
        {
            S32* d = data + i;
            int t1 = i + 1; int n = count - (t1);
            if (n > 0) memmove(d, d + 1, n * 4);
            count--;
            if (clear) memset(data + count, 0, 4);
        }
    }
};
struct L { char pad[4]; S32 count; char pad2[0x18 - 8]; Arr a; };
static inline S32& Inline1(L* l, int i) { return l->a.data[i]; }
extern "C" void fn_80278990(L* l, int v) {
    if (v) {
        Arr* a = &l->a;
        for (int i = a->count - 1; i >= 0; i--) {
            if (Inline1(l, i) == v) {
                (&l->a)->Remove(i);
                l->count--;
            }
        }
    }
}
