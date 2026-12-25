#include "port/types.h"
#include "math/vec.h"
struct Bx {
    Vec3f mn, mx;
    Vec3f Center() const { return (mn + mx) * 0.5f; }
};
struct B { char pad[0x28]; Bx bx; };
struct O { char pad[0x50]; Vec3f c; F32 r; Bx bx; };
// Bounding sphere (centre and half diagonal) and box of a mesh, copied into the object.
extern "C" void fn_8027B8D8(B* b, O* o) {
    o->c = b->bx.Center();
    o->r = (b->bx.mx - o->c).Length();
    o->bx = b->bx;
}
