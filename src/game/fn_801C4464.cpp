#include "port/types.h"
struct Ring { GP(S32) data; S32 count; };
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int& Get(int i) const {
        Ring* q = r; int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; GP(char) sel; };
extern "C" {
char* fn_801C1E9C(Mgr*, const char*);    // element by name
char* VariableContext__Construct(void*, const char*, int);   // element ctor
int CmdCon__AddContext(Mgr*, char*);            // add element
void fn_801C6074(char*, int);            // element dtor
}
// Element by name (0: the default one, "": the selected one), created when missing.
extern "C" char* fn_801C4464(Mgr* o, const char* name)
{
    char* e;
    if (!name) e = (char*)o->ring.Get(0);
    else if (!name[0]) e = o->sel;
    else e = fn_801C1E9C(o, name);
    if (e) return e;
    e = VariableContext__Construct(operator new(0x34), name, 0);
    if (!CmdCon__AddContext(o, e)) {
        if (e) fn_801C6074(e, 3);
        return 0;
    }
    return e;
}
