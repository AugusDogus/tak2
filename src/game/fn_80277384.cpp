#include "port/types.h"
struct A { U16 h0; };
struct B { char p0, p1; U16 h2; S32 i4; };
struct C { char pad[0x9c]; S32 i9c; };
extern "C" {
extern char gScriptSystem[];
void Database__FixupPointerArray(A*);
int Database__GetObjectName(B*);
int Database__FindInCurrentFile(int, int, int);
C* dblGetItem(A*, int);
void fn_80276F5C(C*, A*, int, int);
int IdGenerator__Allocate(char*);
}
extern "C" int Database__LoadChunk96(A* a, B* b, GP(A)* o1, S32* o2) {
    Database__FixupPointerArray(a);
    int r27 = Database__FindInCurrentFile(0x22, Database__GetObjectName(b), 0);
    if (!r27) {
        r27 = Database__FindInCurrentFile(0x23, Database__GetObjectName(b), 0);
        if (!r27) r27 = Database__FindInCurrentFile(0x28, Database__GetObjectName(b), 0);
    }
    int r26 = Database__FindInCurrentFile(0x62, Database__GetObjectName(b), 0);
    for (unsigned short i = 0; i < a->h0; i++) {
        C* c = dblGetItem(a, i);
        fn_80276F5C(c, a, r27, r26);
        c->i9c = IdGenerator__Allocate(gScriptSystem);
    }
    b->h2 &= ~1;
    *o1 = a;
    *o2 = b->i4;
    return 1;
}
