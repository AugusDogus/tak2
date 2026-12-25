#include "port/types.h"
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(unsigned x) const { G r; r.v = v | x; return r; } };
struct O { char pad[0x14]; G fl; };
extern "C" O* ts_PopActor(void* a, void* b, int c);
extern "C" void Protagonist__SetPositiveIncludeTerrain(void* a, void* b) { O* o = ts_PopActor(a, b, 0); o->fl = o->fl | 0x80000000; }
