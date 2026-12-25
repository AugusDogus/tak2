#include "port/types.h"
extern "C" { int fn_802E83E8(void* o, void* n); int fn_802E8890(void* o, int a, void* n, F32* t); void fn_802E8870(void* n); void fn_802E8880(void* n); }
struct N { char pad[0x16c]; GFN(void, cb, (N* n, float t)); char pad2[4]; GP(N) next; };
struct O { char pad[0x10]; GP(N) p10; };
extern "C" void Render__UpdateObjects(O* o, int a) {
    N* n = o->p10;
    while (n) {
        float t;
        int f = 0;
        if (fn_802E83E8(o, n) != 0 || fn_802E8890(o, a, n, &t) == 0) f = 1;
        if (f) fn_802E8870(n);
        else { fn_802E8880(n); n->cb(n, t); }
        n = n->next;
    }
}
