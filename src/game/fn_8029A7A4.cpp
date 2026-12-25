#include "port/types.h"
#include "game/vtab.h"
struct Obj { char a[4]; S32 v4; S32 v8; char b[0x2c4]; S32 v2d0; char c[8]; S32 v2dc; char d[0x3c]; S32 v31c; U16 v320; char e[2]; S32 v324; S32 v328; };
extern "C" {
extern char lbl_803D6A18[];
Obj* fn_8029B984(void);
void SList__PushFront(void* l, void* p);
void View__Init(void* p);
void fn_8029A88C(int a);
}
extern "C" int fn_8029A7A4(int a, int b, int c)
{
    Obj* o = fn_8029B984();
    if (!o) return 0;
    SList__PushFront(lbl_803D6A18, o);
    o->v31c = b;
    o->v320 = c;
    o->v8 = a;
    View__Init((char*)o + 0xc);
    int z = 0;
    o->v2d0 = z;
    o->v2dc = z;
    o->v324 = z;
    o->v328 = z;
    fn_8029A88C(o->v4);
    return o->v4;
}
