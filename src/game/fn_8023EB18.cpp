// ppcdiff-run: PPC_POKE=a1+0xc=0x92000000,0x92000000=0x92100000,0x921000c0=7,0x91ffffcc=7 PPC_ARGS=a2=0
// ppcdiff-run: PPC_POKE=a1+0xc=0x92000000,0x92000034=0x92100000,0x921000c0=9,0x92000000=9 PPC_ARGS=a2=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0xc=0x92000000,0x92000034=0x92100000,0x921000c0=9,0x92000000=9,a4+0=0x3f800000,a4+4=0x40000000,a4+8=0x40400000,a1+0x14=0x40a00000 PPC_ARGS=a2=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

#include "math/vec.h"
extern "C" {
struct Bone { char pad[0xC0]; GP(Bone) parent; char pad2[0x14]; S32 id; };
struct Link { GP(Bone) bone; char pad[48]; };
struct Chain { S32 m0; GP(char) name; S32 m8; GP(Link) links; S32 m10; F32 maxDistSq; };
int fn_8018E650(char*, const char*, ...);
void fn_801C1B80(void*, const char*, ...);
void fn_80241530(Chain*, int, int, int, Vec3f*);
extern char lbl_803807F8[];
extern GP(void) lbl_804056A0;

int fn_8023EB18(Chain* self, int i, int a, Vec3f* out) {
    Bone* b = self->links[i].bone;
    if (b->parent != self->links[i - 1].bone) {
        char buf[256];
        fn_8018E650(buf, lbl_803807F8, i - 1, (char*)self->name, i);
        fn_801C1B80(lbl_804056A0, buf);
        return 0;
    }
    fn_80241530(self, a, b->id, 0, out);
    float d = (*out * *out).Ref().Sum();
    if (!(d <= self->maxDistSq)) self->maxDistSq = d;
    return 1;
}
}
