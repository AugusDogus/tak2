#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; };
extern "C" {
extern GP(N) lbl_803D6A18[];
extern char lbl_803D6A08[];
void fn_8029C638(void* n);
void fn_801BAC74(void* p);
void* memset(void* p, int c, unsigned n);
}
extern "C" void fn_8029A6A0(void)
{
    N* n = lbl_803D6A18[0];
    if (n) do {
        fn_8029C638(n);
        n = n->next;
    } while (n);
    char* g = lbl_803D6A08;
    if (PORT_F(S32, g, 0)) fn_801BAC74(PORT_F(char*, g, 0));
    if (PORT_F(S32, g, 0x24)) fn_801BAC74(PORT_F(char*, g, 0x24));
    int p = PORT_F(S32, g, 0x40);
    if (p) if (p != PORT_F(S32, g, 0x70)) fn_801BAC74((void*)p);
    g = lbl_803D6A08;
    if (PORT_F(S32, g, 0x70)) fn_801BAC74(PORT_F(char*, g, 0x70));
    memset(g, 0, 0xac);
}
