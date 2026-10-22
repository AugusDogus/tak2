#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x40]; GP(S32) p40; char b[0x18]; S32 m[5]; GP(S32) p70; };
extern "C" {
extern S lbl_803D6A08;
extern GP(S32) lbl_803D6A48[];
void fn_801BAC74(void* p);
void* fn_801BA0CC(int n, int a);
void* memset(void* p, int c, unsigned n);
void fn_8029A754(void);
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
        if (s->p40) if (s->p40 != s->p70) fn_801BAC74(s->p40);
        int sz = sum * 4;
        void* p = fn_801BA0CC(sz, 8);
        lbl_803D6A48[0] = (S32*)p;
        memset(p, 0, sz);
        fn_8029A754();
    }
}
