#include "port/types.h"
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(unsigned x) const { G r; r.v = v | x; return r; } };
struct O { char pad[0x1c]; G fl; };
extern "C" O* fn_801D5FBC(void* a, void* b, int c);
extern "C" void fn_8002B830(void* a, void* b) { O* o = fn_801D5FBC(a, b, 0); o->fl = o->fl | 0x80000000; }
