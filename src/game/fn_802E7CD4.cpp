#include "port/types.h"
#include "game/vtab.h"
struct B { S32 pad0; GP(void) v4; S32 cnt1; S32 cnt2; GP(GP(void)) arr1; GP(GP(void)) arr2; };
struct O { char a[0xc]; B b; };
extern "C" void fn_802E7CD4(O* o)
{
    B* b = &o->b;
    int i = 0;
    if (i < b->cnt1) {
        int off = 0;
        do {
            GP(void)* a = b->arr1;
            i++;
            delete (char*)(void*)*(GP(void)*)((char*)a + off);
            off += 4;
        } while (i < b->cnt1);
    }
    if (b->arr1) delete[] (char*)b->arr1;
    int z = 0;
    i = 0;
    b->cnt1 = z;
    b->arr1 = 0;
    if (i < b->cnt2) {
        int off = 0;
        do {
            GP(void)* a = b->arr2;
            i++;
            delete (char*)(void*)*(GP(void)*)((char*)a + off);
            off += 4;
        } while (i < b->cnt2);
    }
    if (b->arr2) delete[] (char*)b->arr2;
    int z2 = 0;
    b->cnt2 = z2;
    b->arr2 = 0;
    if (b->v4) {
        delete[] (char*)b->v4;
        b->v4 = 0;
    }
}
