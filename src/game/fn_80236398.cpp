#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92100000=0x92200000,0x92200000=0x92300000,0x9220000c=0x40,0x9210000c=0x40,0x92100004=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92100000=0x92200000,0x92200000=0x92300000,0x9220000c=0x40,0x9210000c=0x40,0x92100004=0x20
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92100000=0x92200000,0x92200000=0x92300000,0x9220000c=0x40,0x9210000c=0x40,0x9210000c=0x60,0x92100004=0x20,0x92100008=0x10
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92100000=0x92200000,0x92200000=0x92300000,0x9220000c=0x40,0x9210000c=0x40,0x9210000c=0x60,0x92100004=0xffffffff,0x92100008=0x10
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92100000=0
#include "game/vtab.h"
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Q { S32 a; GP(Q) b; };
extern "C" void fn_80236398(int unused, Q* q)
{
    char* n = (char*)q->b;
    if (n) {
        if (F(L*, n, 0)) {
            ((N*)n)->D(2);
            L* l = F(L*, n, 0);
            if (F(int, n, 0xc) == l->head) {
                int p = F(int, n, 4); l->tail = F(int, n, 4);
                
                if (p == -1)
                    l->head = 0;
                else {
                    char* t = l->base + p;
                    int h = F(int, t, 0xc);
                    l->head = h;
                    F(int, t, 8) = h;
                }
            } else {
                char* t = l->base + F(int, n, 8);
                F(int, t, 4) = F(int, n, 4);
                if (F(int, n, 4) != -1)
                    F(int, l->base + F(int, n, 4), 8) = F(int, n, 8);
            }
        } else
            ((N*)n)->D(3);
    }
}
