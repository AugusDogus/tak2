#include "port/types.h"
struct Item { char pad[0x48]; virtual void v0(); virtual void v1(); virtual void v2(); virtual char* Create(); };
extern "C" Item* fn_800869D8(void*, int);
// Create an item of this type from its registered prototype.
extern "C" char* fn_80086A68(void* owner, int type)
{
    Item* p = fn_800869D8(owner, type);
    char* r;
    if (p) r = p->Create();
    else r = 0;
    return r;
}
