#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a2=0x92100000 PPC_POKE=0x803C5D5C=0x10,0x803C5D60=0xf0,0x92100000=0x10
// ppcdiff-run: PPC_ARGS=a2=0x92100000 PPC_POKE=0x803C5D5C=0x10,0x803C5D60=0xf0,0x92100000=0x10 PPC_FEWVALS=3
struct TId { U32 id, mask; };
// Two joints of 0x90 bytes; every field holds the values of the two sides.
struct Joint { F32 scale[2]; F32 swing[2], swingVel[2], twist[2], twistVel[2], swingGoal[2], twistGoal[2]; char pad[0x58]; };
struct P { char pad[0x480]; Joint joints[2]; };
extern "C" TId lbl_803C5D5C[];
extern "C" void fn_80207ACC(char*, char*);
extern "C" void fn_800A4D44(char*, char*);
extern "C" void fn_800A52F0(char* p, char* o)
{
    fn_80207ACC(p, o);
    if ((PORT_F(U32, o, 0) & lbl_803C5D5C[0].mask) != lbl_803C5D5C[0].id) return;
    PORT_F(GP(char), p, 0x410) = o;
    PORT_F(S32, p, 0x414) = 0;
    PORT_F(U32, p, 0x768) |= 0x80000000;
    fn_800A4D44(p, o + 0x34);
    for (int j = 0; j < 2; j++) {
        Joint* q = &((P*)p)->joints[j];
        for (int k = 0; k < 2; k++) {
            if (!(q->swingGoal[k] <= q->swing[k])) q->swingVel[k] = 0.25f;
            else q->swingVel[k] = -0.25f;
            if (!(q->twistGoal[k] <= q->twist[k])) q->twistVel[k] = 2.5f;
            else q->twistVel[k] = -2.5f;
        }
    }
}
