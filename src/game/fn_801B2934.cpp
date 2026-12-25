#include "port/types.h"
extern "C" { void CollisionVolumeSet__Destroy(void*, int); void Heap_Delete(void*); extern char lbl_803798E0[]; extern char lbl_80373600[]; }
struct A { GP(void) vp; GP(void) h; };
extern "C" void Collider__Destroy(A* p, int flags) {
    p->vp = lbl_803798E0;
    if (p->h) CollisionVolumeSet__Destroy(p->h, 3);
    p->vp = lbl_80373600;
    if (flags & 1) Heap_Delete(p);
}
