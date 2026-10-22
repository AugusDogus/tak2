#include "port/types.h"
struct P { char pad[8]; F32 f; };
struct O { char pad[0x20]; GP(P) p; };
extern "C" void fn_802C713C(O* o, float s) { P* p = o->p; if (!p) return; float v = p->f; while (p) v = v * s; p->f = v; }
