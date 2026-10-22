#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x28]; };
struct T { char a[0x70]; S32 n; Ent e[1]; };
extern "C" {
extern T lbl_803D6BE0;
void fn_802999C0(void* e);
}
extern "C" void fn_80299960(void)
{
    int i = 0;
    T* t = &lbl_803D6BE0;
    if (i < t->n) {
        T* q = t;
        Ent* e = t->e;
        do {
            i++;
            fn_802999C0(e);
            e++;
        } while (i < q->n);
    }
}
