#include "port/types.h"
extern "C" {
void fn_802FDF9C(char* b, char* c);
void fn_802FF584(char* a, char* b, char* buf);
void fn_801C211C(int g, char* b, char* buf);
int fn_801C239C(int g, char* b);
void fn_801C1D78(int g, char* b);
extern S32 lbl_804056A0;
}
struct C { char pad[0xc]; char a, b, c, d, e, f; };
extern "C" int fn_802FDF04(char* a, char* b, C* c) {
    char buf[0x100];
    fn_802FDF9C(b, (char*)c);
    fn_802FF584(a, b, buf);
    fn_801C211C(lbl_804056A0, b, buf);
    int r = fn_801C239C(lbl_804056A0, b);
    fn_801C1D78(lbl_804056A0, b);
    c->d = 1;
    c->a = 1;
    c->e = 0;
    c->f = 0;
    c->b = 0;
    return r;
}
