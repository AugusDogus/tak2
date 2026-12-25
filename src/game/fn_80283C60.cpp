#include "port/types.h"
struct A { U16 h0; };
struct B { char p0, p1; U16 h2; S32 i4; };
struct C { S32 p0; U32 i4; S32 p8; };
extern "C" {
void Database__FixupPointerArray(A*);
int Database__GetObjectName(B*);
int Database__FindInCurrentFile(int, int, int);
}
extern "C" int dblGetItem(int, int);
extern "C" int fn_80283C60(A* a, B* b, GP(A)* o1, S32* o2) {
    unsigned short i = 0;
    Database__FixupPointerArray(a);
    int r26 = Database__FindInCurrentFile(0x60, Database__GetObjectName(b), 0);
    int r28 = Database__FindInCurrentFile(0x206, Database__GetObjectName(b), 0);
    Database__FindInCurrentFile(0x207, Database__GetObjectName(b), 0);
    Database__FindInCurrentFile(0x208, Database__GetObjectName(b), 0);
    for (; i < a->h0; i++) {
        C* c = (C*)dblGetItem((int)a, i);
        c->p0 = dblGetItem(r26, c->p0);
        switch (c->i4) {
        case 0x100:
            c->p8 = dblGetItem(r28, c->p8);
            break;
        case 0x400:
            c->p8 = dblGetItem(r28, c->p8);
            break;
        case 0x800:
            c->p8 = dblGetItem(r28, c->p8);
            break;
        default: break;
        }
    }
    b->h2 &= ~1;
    *o1 = a;
    *o2 = b->i4;
    return 1;
}
