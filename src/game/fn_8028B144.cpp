#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; U32 fl; };
extern "C" {
extern GP(N) lbl_803D6238[];
extern char lbl_803D6244[];
void fn_802BAE90(void* p);
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
void fn_8028B2EC(void);
void fn_8028B80C(void);
}
extern "C" void fn_8028B144(void)
{
    N* n = lbl_803D6238[0];
    if (n) do {
        N* c = n;
        n = c->next;
        if (c->fl & 4) {
            fn_802BAE90((char*)c + 4);
            fn_801BBB44(lbl_803D6238, c);
            fn_801BBC00(lbl_803D6244, c);
        }
    } while (n);
    fn_8028B2EC();
    fn_8028B80C();
}
