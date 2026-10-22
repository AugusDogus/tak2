#include "port/types.h"
struct Ch { GP(void) pad; GP(Ch) next0; };
struct Nd { GP(Nd) next; S32 id; S32 pad; GP(Ch) c; };
extern "C" {
extern GP(Nd) lbl_803D6D68[];
extern char lbl_803D6D5C[];
extern char lbl_803831CC[];
void fn_80273894(Nd*, char*);
void fn_80273194(int, int);
void fn_80273380(Nd*);
void fn_801BBB44(void*, Nd*);
void fn_801BBC00(void*, Nd*);
}
extern "C" void fn_802730E8(int id)
{
    Nd* n = lbl_803D6D68[0];
    while (n) {
        if (id == n->id) break;
        n = n->next;
    }
    if (n) {
        fn_80273894(n, lbl_803831CC);
        while (n->c) fn_80273194(id, *(S32*)((char*)n->c + 4));
        fn_80273380(n);
        fn_801BBB44(lbl_803D6D68, n);
        fn_801BBC00(lbl_803D6D5C, n);
    }
}
