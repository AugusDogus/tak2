// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00200000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000000,a1+0x78=0x92000000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000004,a1+0x78=0x92000000,0x92000008=0x3f800000,0x92000000=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000004,a1+0x78=0x92000000,0x92000008=0,0x9200000c=0x3f800000,0x92000004=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000004,a1+0x78=0x92000000,0x92000008=0,0x9200000c=0,0x92000008=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000000,a1+0x78=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x00000000,a1+0x78=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
Vec3f fn_8026FCB8(void*);                // closest point of a path segment
void fn_8026FF48(void*, void*, void*);   // place a path segment at a point
}
struct Driver { VS5(a) virtual void Place(char* o); };
// Positions a water strip emitter (o): a scripted one (flag 0x20 of byte +1) is placed by its driver (+0x78).
// Otherwise the path node comes from +0x78 directly, or (flag 4 of the half-word +2) from a three-way split
// chosen by the signs of the split's +8 and +0xc; the node's segment is placed at +0x60 with the offset +0x10,
// its closest point kept in +0x50 and the distance between the two in +0x5c.
extern "C" void fn_80307C8C(char* o)
{
    if (F(U8, o, 1) & 0x20) {
        F(GP(Driver), o, 0x78)->Place(o);
        return;
    }
    char* node;
    if ((F(U16, o, 2) & 4) == 0) {
        node = F(GP(char), o, 0x78);
    } else {
        char* t = F(GP(char), o, 0x78);
        if (!OGe(0.0f, F(F32, t, 8))) node = F(GP(char), t, 0);
        else if (!OGe(0.0f, F(F32, t, 0xc))) node = F(GP(char), t, 4);
        else node = F(GP(char), t, 8);
    }
    if (node == 0) return;
    fn_8026FF48(node + 0x14, o + 0x60, o + 0x10);
    Vec3f p = fn_8026FCB8(o + 0x60);
    F(Vec3f, o, 0x50) = p;
    float dx = F(F32, o, 0x50) - F(F32, o, 0x60), dy = F(F32, o, 0x54) - F(F32, o, 0x64), dz = F(F32, o, 0x58) - F(F32, o, 0x68);
    F(F32, o, 0x5c) = fn_8018CF54(dx * dx + dy * dy + dz * dz);
}
