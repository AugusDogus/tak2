#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
extern struct Ar* lbl_803D67F8[];
extern struct Ar* lbl_803D67FC[];
extern struct Ar* lbl_803D6800[];
extern struct Ar* lbl_803D6804[];
void fn_8028CBB4(void*);
void fn_801BAC74(void*);
void* memset(void*, int, unsigned int);
}
struct Ar { GP(void) p; S32 a, b; };
extern "C" void fn_8028C644(void)
{
    char* g = lbl_803D62B4;
    if (F(int, g, 0xc)) {
        GP(void)* q = (GP(void)*)(g + 0x480);
        int n = 0x14;
        do {
            void* p = *q;
            q++;
            if (p)
                fn_8028CBB4(p);
        } while (--n);
        char* g2 = lbl_803D62B4;
        fn_801BAC74(F(void*, g2, 0xc));
        fn_801BAC74(F(void*, g2, 0x430));
        fn_801BAC74(F(void*, g2, 0x44c));
        fn_801BAC74(F(void*, g2, 0x468));
        int z = 0;
        Ar* e = F(Ar*, g2, 0x540);
        if (e->p)
            delete e->p;
        e->p = (void*)z;
        e->b = z;
        e->a = z;
        e = F(Ar*, g2, 0x544);
        if (e->p)
            delete e->p;
        e->p = (void*)z;
        e->b = z;
        e->a = z;
        e = F(Ar*, g2, 0x548);
        if (e->p)
            delete e->p;
        e->p = (void*)z;
        e->b = z;
        e->a = z;
        e = F(Ar*, g2, 0x54c);
        if (e->p)
            delete e->p;
        e->p = (void*)z;
        e->b = z;
        e->a = z;
        e = F(Ar*, g2, 0x550);
        if (e->p)
            delete e->p;
        e->p = (void*)n;
        e->b = n;
        e->a = n;
        F(int, g2, 0x564) = n;
        e = F(Ar*, g2, 0x540);
        F(int, g2, 0x554) = n;
        F(int, g2, 0x558) = n;
        F(int, g2, 0x55c) = n;
        F(int, g2, 0x560) = n;
        if (e) {
            if (e->p)
                delete e->p;
            delete e;
        }
        e = lbl_803D67F8[0];
        if (e) {
            if (e->p)
                delete e->p;
            delete e;
        }
        e = lbl_803D67FC[0];
        if (e) {
            if (e->p)
                delete e->p;
            delete e;
        }
        e = lbl_803D6800[0];
        if (e) {
            if (e->p)
                delete e->p;
            delete e;
        }
        e = lbl_803D6804[0];
        if (e) {
            if (e->p)
                delete e->p;
            delete e;
        }
        memset(lbl_803D62B4, 0, 0x60c);
    }
}
