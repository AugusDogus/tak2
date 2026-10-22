#include "port/types.h"
struct Buf { GP(void) data; S32 a; S32 size; S32 cap; S32 d; S32 one; };
struct Obj { GP(Buf) buf; S32 a; S32 one; S32 c; S32 arr[4]; };
extern "C" {
extern char lbl_803828B0[];
}
extern "C" Obj* fn_8025EE18(char* t)
{
    *(GP(char)*)(t + 0x60) = lbl_803828B0;
    int size = 0x28;
    Buf* b = new Buf;
    int cap = 8;
    int zero = 0;
    b->data = new char[0xa0];
    b->size = size;
    b->cap = cap;
    b->one = 1;
    Obj* o = (Obj*)t;
    o->one = 1;
    o->c = zero;
    b->a = zero;
    b->d = zero;
    o->buf = b;
    o->a = zero;
    for (int i = 3; i >= 0; i--) o->arr[i] = 0;
    return o;
}
