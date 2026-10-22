#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct Y { char pad[0x608]; GP(Y) prev; GP(Y) next; };
struct Z { char pad[0x108]; GP(Z) prev; GP(Z) next; };
struct X { S32 f0, f4; GP(Y) f8; GP(Z) fc; GP(X) prev; GP(X) next; };
struct LY { GP(Y) head; GP(Y) tail; S32 a8; S32 count; };
struct LZ { GP(Z) head; GP(Z) tail; S32 a8; S32 count; };
struct LX { GP(X) head; GP(X) tail; S32 a8; S32 count; };
struct O {
    char pad[0x70];
    S32 p70;
    LY ly;
    char pad2[0x10c0 - 0x84];
    S32 p10c0;
    LZ lz;
    char pad3[0x10e8 - 0x10d4];
    LX lx;
};
extern "C" {
Y* fn_80235DF8(int, int);
Z* fn_802304E4(int, int);
void* __builtin_new(unsigned);
}
extern "C" X* fn_8021CF54(O* o, int a, int b) {
    X* n = (X*)__builtin_new(0x18);
    n->f0 = a;
    n->f4 = b;
    Y* y = fn_80235DF8(b, o->p70);
    if (y) {
        LY* l = &o->ly;
        if (l->head == 0) {
            l->tail = y;
            l->head = y;
            y->next = 0;
            y->prev = 0;
        } else {
            y->next = 0;
            y->prev = l->tail;
            l->tail->next = y;
            l->tail = y;
        }
        l->count = l->count + 1;
    }
    n->f8 = y;
    Z* z = fn_802304E4(b, o->p10c0);
    if (z) {
        LZ* l = &o->lz;
        if (l->head == 0) {
            l->tail = z;
            l->head = z;
            z->next = 0;
            z->prev = 0;
        } else {
            z->next = 0;
            z->prev = l->tail;
            l->tail->next = z;
            l->tail = z;
        }
        l->count = l->count + 1;
    }
    LX* l = &o->lx;
    n->fc = z;
    if (l->head == 0) {
        l->tail = n;
        l->head = n;
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = 0;
        n->prev = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->count = l->count + 1;
    return n;
}
