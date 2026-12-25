#include "port/types.h"
#include "game/vtab.h"
extern "C" { void CollisionVolumeSet__DebugDraw(void* a, int b); void fn_80229490(void* a, int b); }
struct P {
        VS8(f0)
    VS6(f1)
    virtual void* s14();
    VS1(f2)
    virtual void* s16();
};
struct O { char pad[0x98]; GP(P) p98; };
extern "C" void fn_8023D804(O* o) {
    P* p = o->p98;
    if (p) {
        if (p->s16()) CollisionVolumeSet__DebugDraw(p->s16(), 1);
        else if (p->s14()) fn_80229490(p->s14(), 0);
    }
}
