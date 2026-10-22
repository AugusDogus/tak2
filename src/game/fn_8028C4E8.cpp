#include "port/types.h"
struct T { GP(void) a; GP(void) b; GP(void) c; };
struct G {
    char pad[0x480]; GP(void) list[20];
    char pad2[0x520 - 0x4d0]; S32 i520; S32 i524; S16 s528; S16 pad3; S32 i52c; S32 i530; S32 i534;
    char pad4[0x540 - 0x538]; GP(T) t[5];
    S32 i554, i558, i55c, i560, i564;
    char pad5[0x584 - 0x568]; S32 i584, i588, i58c, i590, i594, i598;
};
extern "C" {
extern G lbl_803D62B4;
void fn_8028D47C(int);
void fn_8028D5A4(int);
void fn_8028CBB4(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_8028C4E8(void)
{
    int n = 20;
    fn_8028D47C(0);
    fn_8028D5A4(0);
    G* g = &lbl_803D62B4;
    g->i52c = 1;
    g->i520 = 0;
    g->i530 = 0;
    g->i534 = 0;
    GP(void)* p = g->list;
    do {
        if (*p) fn_8028CBB4(*p);
        p++;
    } while (--n);
    G* h = &lbl_803D62B4;
    h->s528 = -0x7000;
    h->i524 = 0;
    {
        T* t = h->t[0];
        if (t->a) fn_801BB9E0(t->a);
        t->b = 0;
        t->c = 0;
        t->a = 0;
    }
    {
        T* t = h->t[1];
        if (t->a) fn_801BB9E0(t->a);
        t->b = 0;
        t->c = 0;
        t->a = 0;
    }
    {
        T* t = h->t[2];
        if (t->a) fn_801BB9E0(t->a);
        t->b = 0;
        t->c = 0;
        t->a = 0;
    }
    {
        T* t = h->t[3];
        if (t->a) fn_801BB9E0(t->a);
        t->b = 0;
        t->c = 0;
        t->a = 0;
    }
    {
        T* t = h->t[4];
        if (t->a) fn_801BB9E0(t->a);
        t->b = 0;
        t->c = 0;
        t->a = 0;
    }
    h->i598 = 0;
    h->i554 = 0;
    h->i558 = 0;
    h->i55c = 0;
    h->i560 = 0;
    h->i564 = 0;
    h->i584 = 0;
    h->i588 = 0;
    h->i58c = 0;
    h->i590 = 0;
    h->i594 = 0;
}
