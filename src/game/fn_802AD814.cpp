#include "port/types.h"
#include "game/vtab.h"
struct P { char a[0x18]; S32 v18; };
struct O { char a[0x40]; F32 m[16]; char b[0x48]; GP(O) c8; char c[4]; GP(P) p0d0; char d[8]; U32 dc; };
extern "C" { void Bone__MarkHierarchyDirty(O* o); }
extern "C" int Bone__SetTransformMatrix(O* o, F32* src)
{
    if (o) {
        F32* d = o->m;
    d[0] = src[0];
    d[1] = src[1];
    d[2] = src[2];
    d[3] = src[3];
    d[4] = src[4];
    d[5] = src[5];
    d[6] = src[6];
    d[7] = src[7];
    d[8] = src[8];
    d[9] = src[9];
    d[10] = src[10];
    d[11] = src[11];
    d[12] = src[12];
    d[13] = src[13];
    d[14] = src[14];
    d[15] = src[15];
        unsigned f = o->dc & ~0x400000;
        unsigned orig = o->dc;
        o->dc = f;
        if (!(orig & 0x800000)) {
            O* c = o->c8;
            o->dc = f | 0x800000;
            if (c) Bone__MarkHierarchyDirty(c);
        }
        o->p0d0->v18 = 1;
    }
}
