#include "port/types.h"
struct A { unsigned char type; char p1; U16 f2; };
struct B { char p0; char p1; U16 f2; S32 f4; };
struct G { char pad[0x10]; S32 f10; };
extern "C" {
extern G gDataPath;
int Database__GetObjectName(B*);
int Database__FindInCurrentFile(int, int, int);
int dblFindSection(int, int, int, int);
void fn_80282664(A*, int, int);
void fn_8028278C(A*, int, int);
int fn_80282998(A*);
int fn_80282594(A*, int);
}
extern "C" int fn_80282280(A* a, B* b, GP(A)* o1, S32* o2) {
    int r28 = Database__FindInCurrentFile(0x67, Database__GetObjectName(b), 0);
    int r = 0;
    G* g = &gDataPath;
    if (g->f10) r = dblFindSection(0x67, Database__GetObjectName(b), g->f10, 0);
    switch (a->type) {
    case 0x15: fn_8028278C(a, r28, r); break;
    case 0x11: fn_80282664(a, r28, r); break;
    case 0x10: case 0x13: break;
    }
    if (a->f2 & 0x40) fn_80282594(a, fn_80282998(a));
    b->f2 &= ~1;
    *o1 = a;
    *o2 = b->f4;
    return 1;
}
