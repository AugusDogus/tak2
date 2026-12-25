#include "port/types.h"
struct Rec { GP(char) name; S32 id; };
extern "C" Rec* FindActorTypeInfo(void*, void*);
// Id of the named entry, or -1.
extern "C" int ActorTypeIdFromName(void* a, void* b)
{
    Rec* r = FindActorTypeInfo(a, b);
    if (r) return r->id;
    return -1;
}
