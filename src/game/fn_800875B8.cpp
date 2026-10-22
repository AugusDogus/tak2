#include "port/types.h"
struct Rec { GP(char) name; S32 id; };
extern "C" Rec* fn_80087434(void*, void*);
// Id of the named entry, or -1.
extern "C" int fn_800875B8(void* a, void* b)
{
    Rec* r = fn_80087434(a, b);
    if (r) return r->id;
    return -1;
}
