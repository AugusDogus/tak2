#include "port/types.h"
extern "C" { void fn_80277718(void* p, int a); int Database__GetReferencedObject(void* o, int i); void* memset(void*, int, unsigned int); }
struct O { char b0; unsigned char b1; char pad[0x7a]; char t[16]; char pad2[0x14]; GP(void) pa0; };
extern "C" void RenderInstance__ReleaseRuntimeData(O* o) {
    if (o->pa0) { fn_80277718(o->pa0, 3); o->pa0 = 0; }
    if (!(o->b1 & 0x20)) {
        int i; char* p;
        for (i = 0, p = o->t; i < 2; i++, p += 8) {
            if (Database__GetReferencedObject(o, i)) memset(p, 0, 8);
        }
    }
}
