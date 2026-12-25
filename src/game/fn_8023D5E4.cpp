#include "port/types.h"
struct Model { S32 a, b; };
struct Obj { char pad[0x1a8]; Model slots[3]; S32 state[3]; };
extern "C" {
Model* Model__FindLoaded(int id);
Model* fn_801CB364(void* g, int id, int a, int b);
int fn_801C035C(Model* p, int id);
extern char gDataPath[];
}
extern "C" void fn_8023D5E4(int u, Obj* x, int i, int id) {
    Model* p = Model__FindLoaded(id);
    if (!p) {
        p = fn_801CB364(gDataPath, id, 0, 0);
        if (!p) return;
        fn_801C035C(p, id);
    }
    if (p->a && p->a == x->slots[i].a) return;
    if (p->b && p->b == x->slots[i].b) return;
    x->slots[i] = *p;
    x->state[i] = 0;
}
