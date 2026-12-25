#include "port/types.h"
extern "C" { void DebugSession__Printf(void* o, const char* f, ...); void fclose(void* p); void DebugWindowGroup__Release(void* p); extern char lbl_80384EA0[]; }
struct O { GP(void) a; S32 pad; GP(void) b; };
extern "C" void DebugSession__Close(O* o) {
    DebugSession__Printf(o, lbl_80384EA0);
    if (o->a) { fclose(o->a); o->a = 0; }
    if (o->b) { DebugWindowGroup__Release(o->b); o->b = 0; }
}
