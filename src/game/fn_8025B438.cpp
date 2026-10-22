#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct Obj { char pad[0xcc]; char sub[0xb4]; S32 h; char pad2[0x54]; char name[1]; };
extern "C" {
int fn_80261218(void*, void*);
void fn_8026A334(int);
int fn_8025DBA8(void*, int);
int fn_80260120(void*, int);
}
extern "C" int fn_8025B438(Obj* o, void* name)
{
    int ok;
    o->h = fn_80261218(name, o->name);
    if (o->h) {
        fn_8026A334(o->h);
        fn_8025DBA8(o, o->h);
        fn_80260120(o->sub, o->h);
        ok = 1;
    } else
        ok = 0;
    return ok;
}
