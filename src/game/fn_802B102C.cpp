#include "port/types.h"
struct Obj { int a, b; U32 flags; int len, end; };
struct Slot { int c, unk4, a, b, d; GP(Obj) obj; GP(void) outp; };
struct Pool { U32 count; int unk4, unk8; GP(Slot) slots; };
extern "C" {
int fn_802B115C(Slot*);
void fn_802B01AC(Obj*, float);
void fn_802B02D0(Obj*, int);
}
extern "C" int fn_802B102C(Pool* l, int a, int b, int c, int d, Obj* obj, GP(Slot)* outp)
{
    if (l) {
        for (U32 i = 0; i < l->count; i++) {
            if (fn_802B115C(&l->slots[i])) {
                l->slots[i].c = c;
                l->slots[i].a = a;
                l->slots[i].b = b;
                l->slots[i].d = d;
                l->slots[i].obj = obj;
                l->slots[i].outp = outp;
                *outp = &l->slots[i];
                if (obj) {
                    fn_802B01AC(obj, 1.0f);
                    if (!(obj->flags & 0x20)) {
                        fn_802B02D0(obj, 2);
                        obj->end = obj->len;
                        obj->flags |= 8;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
