#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x40]; GP(S32) p40; char b[0x18]; S32 m[5]; GP(S32) p70; };
extern "C" {
extern S lbl_803D6A08;
extern GP(S32) lbl_803D6A48[];
int MemFree(void* p);
void* MemAlloc(int n, int a);
void* memset(void* p, int c, unsigned n);
void SceneMgr__LayoutBuckets(void);
}
extern "C" void fn_8029A9C0(S32* arr)
{
    int sum = 0;
    S* s = &lbl_803D6A08;
    S32* m = s->m;
    int changed = 0;
    int off = 0;
    int cnt = 5;
    do {
        char* e = (char*)off;
        e += (int)arr;
        int v = *(S32*)e;
        if (v > m[0]) {
            m[0] = v;
            changed = 1;
        }
        sum += m[0];
        off += 4;
        m++;
    } while (--cnt);
    if (changed) {
        s = &lbl_803D6A08;
        if (s->p40) if (s->p40 != s->p70) MemFree(s->p40);
        int sz = sum * 4;
        void* p = MemAlloc(sz, 8);
        lbl_803D6A48[0] = (S32*)p;
        memset(p, 0, sz);
        SceneMgr__LayoutBuckets();
    }
}
