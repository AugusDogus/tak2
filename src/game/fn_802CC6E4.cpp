#include "port/types.h"
#include "game/vtab.h"
struct Nv {
    char d0[8]; GP(Nv) next; char d1[4];
    VS8(a) VS7(b)
    virtual int s15();
};
struct L { char a[4]; GP(Nv) head; };
extern "C" int fn_802CC6E4(L* l)
{
    Nv* n = l->head;
    int sum = 0;
    if (n) {
        do {
            int r = n->s15();
            n = n->next;
            sum = sum + 1 + r;
        } while (n);
    }
    return sum;
}
