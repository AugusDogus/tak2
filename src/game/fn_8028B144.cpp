#include "port/types.h"
struct N { GP(N) next; U32 fl; };
struct List { GP(N) head; GP(N) tail; S32 count; };
struct G { char a[0x14]; List used; List done; };
extern "C" {
extern G lbl_803D6224;
void fn_802BAE90(void* p);
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
void fn_8028B2EC(void);
void fn_8028B80C(void);
}
extern "C" void fn_8028B144(void)
{
    N* n = lbl_803D6224.used.head;
    while (n) {
        N* c = n;
        n = n->next;
        if (c->fl & 4) {
            fn_802BAE90((char*)c + 4);
            fn_801BBB44(&lbl_803D6224.used, c);
            fn_801BBC00(&lbl_803D6224.done, c);
        }
    }
    fn_8028B2EC();
    fn_8028B80C();
}
