#include "port/types.h"
struct Key { S32 x0; U8 textured; U8 pad5; U16 id; U8 b8, b9, ba, bb, bc, bd; char padE[0x22]; };
struct Tab { char pad[0x30]; S32 h[8]; U16 id[8]; U8 b60[8], b68[8], b70[8], b78[8]; };
struct T { char pad[0x14]; GP(Tab) t; };
extern "C" {
extern S32 lbl_804058E4;
int fn_802BCDF0(int, Key*, int, int);
}
extern "C" void fn_802BDD70(T* o, int i, unsigned short id, int b6, int b7, int b8, int b9, int b10)
{
    Key k;
    k.textured = id != 0;
    k.id = id;
    k.b8 = b6;
    k.ba = b7;
    k.bb = b8;
    k.bc = b9;
    k.b9 = b10;
    k.bd = 0;
    o->t->h[i] = fn_802BCDF0(lbl_804058E4, &k, 0, 0);
    o->t->id[i] = id;
    o->t->b60[i] = b7;
    o->t->b68[i] = b8;
    o->t->b70[i] = b9;
    o->t->b78[i] = b10;
}
