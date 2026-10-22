#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
void fn_802EE26C(void*);
void fn_802EE140(void*, int);
}
extern "C" void fn_802EC7A0(char* o, char* n)
{
    if (n) {
        char* sub = n + 0x3c;
        fn_802EE26C(sub);
        char* a = F(char*, n, 0x38);
        if (a) {
            if (F(L*, a, 0)) {
                ((N*)a)->D(2);
                L* l = F(L*, a, 0);
                if (F(int, a, 0xc) == l->head) {
                    l->tail = F(int, a, 4);
                    int p = F(int, a, 4);
                    if (p == -1)
                        l->head = 0;
                    else {
                        char* t = l->base + p;
                        int h = F(int, t, 0xc);
                        l->head = h;
                        F(int, t, 8) = h;
                    }
                } else {
                    char* t = l->base + F(int, a, 8);
                    F(int, t, 4) = F(int, a, 4);
                    if (F(int, a, 4) != -1)
                        F(int, l->base + F(int, a, 4), 8) = F(int, a, 8);
                }
            } else
                ((N*)a)->D(3);
        }
        char* lst = o + 0x44;
        if (F(char*, o, 0x44) == n)
            F(char*, o, 0x44) = F(char*, n, 0x44);
        else
            F(char*, F(char*, n, 0x40), 0x44) = F(char*, n, 0x44);
        if (F(char*, lst, 4) == n)
            F(char*, lst, 4) = F(char*, n, 0x40);
        else
            F(char*, F(char*, n, 0x44), 0x40) = F(char*, n, 0x40);
        int z = 0;
        F(int, n, 0x44) = z;
        F(int, n, 0x40) = z;
        F(int, lst, 0xc) = F(int, lst, 0xc) - 1;
        if (n) {
            fn_802EE140(sub, 2);
            delete n;
        }
    }
}
