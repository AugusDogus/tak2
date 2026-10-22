#include "port/types.h"
extern "C" {
extern char lbl_8037AE60[];
int fn_80191044(char*, const char*, int);
}
// Script variable base: flags, vtable (+4), name (47 characters), two fields.
struct Var { S32 flags; GP(char) vt; char name[0x2f]; char end; S32 a; S32 b; };
extern "C" Var* fn_801C4748(Var* v, int flags, const char* name, int a, int b)
{
    v->flags = flags;
    v->vt = lbl_8037AE60;
    fn_80191044(v->name, name, 0x2f);
    v->a = a;
    v->end = 0;
    v->b = b;
    return v;
}
