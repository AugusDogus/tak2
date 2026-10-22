#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000000,0x81000004=0x10,0x81000008=0x82000000,0x82000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000000,0x81000004=0x10,0x81000008=0x82000100,0x82000010=0x82000100
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000100,0x81000004=0x10,0x81000008=0x82000000,0x82000110=0x82000000,0x82000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000100,0x81000004=0x10,0x81000008=0x82000200,0x82000110=0x82000000,0x82000010=0x82000200
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000100,0x81000004=0x10,0x81000008=0x82000100,0x82000110=0
// ppcdiff-run: PPC_ARGS=a2=0
#include "game/slist.h"
struct L : SList {
    void Remove(char* x) {
        char* p = head;
        char* prev;
        if (p == x) {
            head = Next(x);
            if (tail == x) tail = 0;
            return;
        }
        for (;;) {
            prev = p;
            p = Next(prev);
            if (p == x) break;
            if (!p) break;
        }
        if (p != x) return;
        if (tail == x) tail = prev;
        Next(prev) = Next(x);
    }
};
extern "C" void fn_801BBB44(L* l, char* x) { l->Remove(x); }
