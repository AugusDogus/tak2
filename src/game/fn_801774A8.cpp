// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000,0x9220000a=0x00030000,a1+0xa3c=1,a1+0xa00=0,0x92005bc4=0x92300000 PPC_RET=fn_80119BE8=0,fn_80119C38=1,fn_80119CC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000,0x9220000a=0x00090000,a1+0xa3c=1,a1+0xa00=0x3f800000 PPC_RET=fn_80119BE8=0,fn_80119C38=0,fn_80119CC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000,0x9220000a=0x00050000,a1+0xa3c=1 PPC_RET=fn_80119BE8=0,fn_80119C38=0,fn_80119CC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000,0x9220000a=0x00020000,a1+0xa3c=0 PPC_RET=fn_80119BE8=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000 PPC_RET=fn_80119BE8=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000,0x9220000a=0x00070000,a1+0xa3c=1,0x92005bc4=0x92300000 PPC_RET=fn_80119BE8=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x921000f0=0x92200000,0x9220000a=0x00070000,a1+0xa3c=1,0x92005bc4=0x92300000 PPC_RET=fn_80119BE8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_80119BE8(char*, int);                      // button held
int fn_80119C38(void*, int);                      // button pressed
int fn_80119CC8(char* t, int i);                  // button released
void fn_801187FC(char*, int, int, int, int, int); // set the move mode
char* fn_8021467C(void*, int);                    // camera mode object by id
void fn_80106A3C(char* p);                        // camera: snap behind
}
// Owns .rodata 0x80365DA4-0x80365DAC (0.5, 8): the literals are used only here.
// Jump-off handling of a mount (owner at +0, pad +0x330, button 4): while the button is not held and the mount
// kind (+0xa of the model record) is 2, 3, 7 or 9, an armed press (+0xa3c) sets move mode 0xc04 and, when the
// ride timer (+0xa00) is below 0.5, lifts the owner and the mount by 8 units, flags the hop (+0xa04) and snaps
// camera mode 14 behind; the drop timer (+0x954) is cleared. The arm flag follows press / release of the button.
extern "C" void fn_801774A8(char* c)
{
    char* o = F(GP(char), c, 0);
    S16 kind = F(S16, F(GP(char), F(GP(char), o, 0x80), 0xf0), 0xa);
    if (!fn_80119BE8(F(GP(char), o, 0x330), 4)) {
        U8 k = (U8)kind;
        if (k == 3 || k == 7 || k == 2 || k == 9) {
            if (F(S32, c, 0xa3c) != 0) {
                fn_801187FC(F(GP(char), c, 0), 0xc04, 0, 0, 0, 1);
                if (!(F(F32, c, 0xa00) >= 0.5f)) {
                    Vec3f* pos = &F(Vec3f, F(GP(char), c, 0), 0x64);
                    Vec3f* mpos = &F(Vec3f, c, 0xbec);
                    float lift = 8.0f;
                    pos->y += lift;
                    mpos->y += lift;
                    F(S32, c, 0xa04) = 1;
                    fn_80106A3C(fn_8021467C(F(GP(char), F(GP(char), c, 0), 0x5bc4) + 0x70, 0xe));
                }
                F(S32, c, 0x954) = 0;
            }
        }
    }
    if (fn_80119C38(F(GP(char), F(GP(char), c, 0), 0x330), 4)) F(S32, c, 0xa3c) = 1;
    if (fn_80119CC8(F(GP(char), F(GP(char), c, 0), 0x330), 4)) F(S32, c, 0xa3c) = 0;
}
