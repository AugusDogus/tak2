#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
struct It { unsigned char kind; char pad; U16 flags; char pad1[0x28]; S32 f2c; };
struct G { char pad[0x10]; S32 i10; };
extern "C" {
extern G gDataPath;
void Database__FixupPointerArray(T*);
int Database__GetObjectName(Q*);
int Database__FindInCurrentFile(int, int, int);
int dblFindSection(int, int, int, int);
It* dblGetItem(T*, int);
void fn_80282664(It*, int, int);
void fn_8028278C(It*, int, int);
int fn_80282998(It*);
int fn_80282594(It*, int);
}
extern "C" int fn_80282384(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    It* prev = 0;
    Database__FixupPointerArray(t);
    int g = 0;
    int r28 = Database__FindInCurrentFile(0x67, Database__GetObjectName(q), 0);
    G* gg = &gDataPath;
    if (gg->i10) g = dblFindSection(0x67, Database__GetObjectName(q), gg->i10, 0);
    for (int i = 0; i < t->count; i++) {
        It* it = dblGetItem(t, i);
        switch (it->kind) {
        case 0x15: fn_8028278C(it, r28, g); break;
        case 0x11: fn_80282664(it, r28, g); break;
        case 0x10: case 0x13: break;
        }
        if (it->flags & 0x40) {
            if ((it->flags & 1) == 0) {
                fn_80282594(it, fn_80282998(it));
                prev = it;
            } else {
                it->f2c = prev->f2c;
            }
        }
    }
    q->flags &= ~1;
    *a = t;
    *b = (void*)q->f4;
    return 1;
}
