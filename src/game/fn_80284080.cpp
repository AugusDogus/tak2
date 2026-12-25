#include "port/types.h"
extern "C" { int Database__GetObjectName(void* x); int Database__FindInCurrentFile(int a, int b, int c); void fn_80282010(void* a, void* b, int c); void SceneTree__Relocate(void* o); }
struct X { char pad[2]; U16 h2; S32 p4; };
extern "C" int SceneTree__LoadChunk(void* o, X* x, GP(void)* out1, S32* out2) {
    int r = Database__GetObjectName(x);
    int p = Database__FindInCurrentFile(0x60, r, 0);
    fn_80282010(o, o, p);
    SceneTree__Relocate(o);
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
