#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_80363164[];
}
static inline Vec3f& NodePos(char* path, int i) { return F(Vec3f, F(GP(char), path, 0x418) + i * 0x34, 0x28); }

// Move the path follower back by speed (+0x9c) * dt from its segment offset (+0xa4) in segment +0xa0: while the offset
// (+0x70) is negative, step to the previous segment (+0x64) of the path (+0x7c, 0x34-byte nodes) and add its length;
// clamp at the first segment.
extern "C" void fn_8014344C(char* o, float dt) {
    F(F32, o, 0x70) = F(F32, o, 0xa4) - F(F32, o, 0x9c) * dt;
    F(U16, o, 0x64) = F(U16, o, 0xa0);
    if (F(F32, o, 0x70) < lbl_80363164[0]) {
        do {
            if (F(U16, o, 0x64) == 1) {
                F(F32, o, 0x70) = lbl_80363164[0];
                return;
            }
            short i = --F(U16, o, 0x64);
            char* path = F(GP(char), o, 0x7c);
            F(F32, o, 0x70) = F(F32, o, 0x70) + (NodePos(path, i) - NodePos(path, i - 1)).Length();
        } while (F(F32, o, 0x70) < lbl_80363164[0]);
    }
}
