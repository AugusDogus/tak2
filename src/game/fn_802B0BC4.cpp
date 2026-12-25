#include "port/types.h"
extern "C" { void Instance__BindAnimationTracks(void* a, void* b, int d, int e); int fn_802AD030(void* a, void* n, void* b, int c, int d, int e); void Bone__MarkTransformDirty(void* n); void fn_802AD8FC(void* n); }
struct Nd { char pad[0x40]; char b40[0x84]; GP(void) c4; char pad2[0xc]; GP(void) d4; };
struct Ent { S32 a; GP(Nd) first; };
struct B { char pad[0x14]; GP(Ent) tbl; };
extern "C" void Instance__ApplyAnimation(void* a, B* b, int c, int d, int e) {
    Instance__BindAnimationTracks(a, b, d, e);
    char* q = (char*)(d << 3);
    q += (int)b->tbl;
    Nd* n = *(GP(Nd)*)(q + 4);
    while (n) {
        if (n->d4) {
            fn_802AD030(n->d4, n, n->b40, c, !!(e & 0x10), 0);
            Bone__MarkTransformDirty(n);
        } else fn_802AD8FC(n);
        n = (Nd*)n->c4;
    }
}
