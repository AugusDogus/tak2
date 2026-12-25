#include "port/types.h"
struct List {
    char pad[0x18];
    S32 n;
    int Count() { return n; }
};
struct Obj {
    char pad[0x20];
    S32 flags;
    char pad24[0x10];
    GP(List) list;
    int Count() { if (list) return list->Count(); return 0; }
};
struct Rec { S32 f0; char pad[0x50]; S32 f54; };
extern "C" void fn_8022BB40(Obj* o);
// Prepares the object; when the child (+0x34) has entries clears the two fields of the record and returns 1.
extern "C" int fn_8022E6E0(Obj* o, Rec* r)
{
    if ((o->flags & 1) == 0) fn_8022BB40(o);
    if (o->Count() <= 0) return 0;
    r->f0 = 0;
    r->f54 = 0;
    return 1;
}
