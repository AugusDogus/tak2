#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
struct It { unsigned char kind; char pad; U16 flags; char pad1[0x28]; S32 f2c; };
struct G { char pad[0x10]; S32 i10; };
extern "C" {
extern G lbl_803D53E4;
void fn_80275A18(T*);
int fn_80273A7C(Q*);
int fn_80274FA8(int, int, int);
int fn_80274F60(int, int, int, int);
It* fn_80275B34(T*, int);
void fn_80282664(It*, int, int);
void fn_8028278C(It*, int, int);
int fn_80282998(It*);
int fn_80282594(It*, int);
}
extern "C" int fn_80282384(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    It* prev = 0;
    fn_80275A18(t);
    int g = 0;
    int r28 = fn_80274FA8(0x67, fn_80273A7C(q), 0);
    G* gg = &lbl_803D53E4;
    if (gg->i10) g = fn_80274F60(0x67, fn_80273A7C(q), gg->i10, 0);
    for (int i = 0; i < t->count; i++) {
        It* it = fn_80275B34(t, i);
        switch (it->kind) {
        case 0x11:
            fn_80282664(it, r28, g);
            break;
        case 0x13:
            break;
        case 0x15:
            fn_8028278C(it, r28, g);
            break;
        default:
            break;
        }
        if (it->flags & 0x40) {
            if (!(it->flags & 1)) {
                prev = it;
                fn_80282594(it, fn_80282998(it));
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
