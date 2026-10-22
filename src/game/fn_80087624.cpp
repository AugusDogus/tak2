#include "port/types.h"
struct Flags { U32 v; Flags(unsigned x) : v(x) {} Flags(const Flags& o) : v(o.v) {} };
struct Rec { GP(char) name; S32 id; S32 pad8; U32 flags; };
extern "C" {
extern Flags lbl_80405BBC;
Rec* fn_80087434(void*);
}
// Type flags of the named entry (default flags when unknown).
extern "C" Flags fn_80087624(void* name)
{
    Rec* r = fn_80087434(name);
    if (r) return Flags(r->flags);
    return lbl_80405BBC;
}
