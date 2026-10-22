#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Dt { virtual void Dtor(int); };
struct Ls { GP(char) head; GP(char) tail; S32 owns; S32 count; };
// Unlink n from l with link offsets PV (prev) and NX (next)
#define UNLINK(l, n, PV, NX) \
    if ((l)->head == (n)) (l)->head = F(char*, n, NX); else F(char*, F(char*, n, PV), NX) = F(char*, n, NX); \
    if ((l)->tail == (n)) (l)->tail = F(char*, n, PV); else F(char*, F(char*, n, NX), PV) = F(char*, n, PV);
extern "C" void fn_802DC678(char* o, unsigned flags)
{
    Ls* a = (Ls*)(o + 0x14);
    Ls* b = (Ls*)(o + 0x24);
    Ls* c = (Ls*)(o + 0x4);
    char* n = a->head;
    if (n) {
        do {
            char* nx = F(char*, n, 0x10);
            UNLINK(a, n, 0xc, 0x10)
            F(int, n, 0xc) = 0;
            F(int, n, 0x10) = 0;
            a->count--;
            delete n;
            n = nx;
        } while (n);
    }
    n = b->head;
    if (n) {
        do {
            char* nx = F(char*, n, 0x14);
            UNLINK(b, n, 0x10, 0x14)
            F(int, n, 0x10) = 0;
            F(int, n, 0x14) = 0;
            b->count--;
            delete n;
            n = nx;
        } while (n);
    }
    char* m = c->head;
    if (m) {
        do {
            char* cur = m;
            m = F(char*, m, 0x3b4);
            UNLINK(c, cur, 0x3b0, 0x3b4)
            F(int, cur, 0x3b0) = 0;
            F(int, cur, 0x3b4) = 0;
            c->count--;
            if (cur)
                ((Dt*)cur)->Dtor(3);
        } while (m);
    }
    if (b->owns && F(int, o, 0x24)) {
        do {
            char* t = b->head;
            char* nx = F(char*, t, 0x14);
            b->head = nx;
            if (b->tail == t)
                b->tail = F(char*, t, 0x10);
            else
                F(char*, F(char*, t, 0x14), 0x10) = F(char*, t, 0x10);
            if (b->owns)
                delete t;
            else {
                F(int, t, 0x14) = 0;
                F(int, t, 0x10) = 0;
            }
            b->count--;
        } while (b->head);
    }
    if (a->owns && F(int, o, 0x14)) {
        do {
            char* t = a->head;
            b = b;
            a->head = F(char*, t, 0x10);
            if (a->tail == t)
                a->tail = F(char*, t, 0xc);
            else
                F(char*, F(char*, t, 0x10), 0xc) = F(char*, t, 0xc);
            if (a->owns)
                delete t;
            else {
                F(int, t, 0x10) = 0;
                F(int, t, 0xc) = 0;
            }
            a->count--;
        } while (a->head);
    }
    if (c->owns && F(int, o, 0x4)) {
        do {
            char* t = c->head;
            c->head = F(char*, t, 0x3b4);
            if (c->tail == t)
                c->tail = F(char*, t, 0x3b0);
            else
                F(char*, F(char*, t, 0x3b4), 0x3b0) = F(char*, t, 0x3b0);
            if (c->owns) {
                if (t)
                    ((Dt*)t)->Dtor(3);
            } else {
                F(int, t, 0x3b4) = 0;
                F(int, t, 0x3b0) = 0;
            }
            c->count--;
        } while (c->head);
    }
    if (flags & 1)
        delete o;
}
