#include "port/types.h"
struct Ch { GP(void) pad; GP(Ch) next0; };
struct Nd { GP(Nd) next; S32 id; S32 pad; GP(Ch) c; };
extern "C" {
extern GP(Nd) lbl_803D6D68[];
extern char lbl_803D6D5C[];
extern char lbl_803831CC[];
void fn_80273894(Nd*, char*);
void Database__UnloadRecord(int, int);
void fn_80273380(Nd*);
void SList__Remove(void*, Nd*);
void SList__PushFront(void*, Nd*);
}
extern "C" void Database__UnloadType(int id)
{
    Nd* n = lbl_803D6D68[0];
    while (n) {
        if (id == n->id) break;
        n = n->next;
    }
    if (n) {
        fn_80273894(n, lbl_803831CC);
        while (n->c) Database__UnloadRecord(id, *(S32*)((char*)n->c + 4));
        fn_80273380(n);
        SList__Remove(lbl_803D6D68, n);
        SList__PushFront(lbl_803D6D5C, n);
    }
}
