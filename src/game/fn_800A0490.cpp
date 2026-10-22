// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_POKE=a1+8=0
// ppcdiff-run: PPC_FEWVALS=2 PPC_POKE=a1+8=0x92100000,0x92100008=0x92100100,0x92100108=0
// ppcdiff-run: PPC_POKE=a1+8=0x92100000,0x92100008=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x20=0,a1+0x24=0,a1+0x28=0,a1+0x2c=0,a1+0x30=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x48=0,a1+0x4c=0,a1+0x50=0,a1+0x54=0,a1+0x58=0,a1+0x5c=0,a1+0x60=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0,a1+0x70=0,a1+0x74=0,a1+0x78=0,a1+0x7c=0,a1+0x80=0,a1+0x84=0,a1+0x88=0,a1+0x8c=0,a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0,a1+0xac=0,a1+0xb0=0,a1+0xb4=0,a1+0xb8=0,a1+0xbc=0,a1+0xc0=0,a1+0xc4=0,a1+0xc8=0,a1+0xcc=0,a1+0xd0=0,a1+0xd4=0,a1+0xd8=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x20=0,a1+0x24=0,a1+0x28=0,a1+0x2c=0,a1+0x30=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x48=0,a1+0x4c=0,a1+0x50=0,a1+0x54=0,a1+0x58=0,a1+0x5c=0,a1+0x60=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0,a1+0x70=0,a1+0x74=0,a1+0x78=0,a1+0x7c=0,a1+0x80=0,a1+0x84=0,a1+0x88=0,a1+0x8c=0,a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0,a1+0xac=0,a1+0xb0=0,a1+0xb4=0,a1+0xb8=0,a1+0xbc=0,a1+0xc0=0,a1+0xc4=0,a1+0xc8=0,a1+0xcc=0,a1+0xd0=0,a1+0xd4=0,a1+0xd8=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_8009D3D8(char* p);               // refresh an emitter chain from its parameters
}
// fcmpu + beq: equal unless different or unordered.
static inline bool SameF(char* s, int cur) { return F(F32, s, cur + 4) == F(F32, s, cur); }
static inline void SyncF(char* s, int cur, int* changed)
{
    if (!SameF(s, cur)) {
        F(F32, s, cur + 4) = F(F32, s, cur);
        *changed = 1;
    }
}
static inline void SyncI(char* s, int cur, int* changed)
{
    if (F(S32, s, cur + 4) != F(S32, s, cur)) {
        F(S32, s, cur + 4) = F(S32, s, cur);
        *changed = 1;
    }
}
static inline void SyncV(char* s, int cur, int* changed)
{
    int shadow = cur + 0xc;
    bool same = F(F32, s, shadow) == F(F32, s, cur) && F(F32, s, shadow + 4) == F(F32, s, cur + 4) && F(F32, s, shadow + 8) == F(F32, s, cur + 8);
    if (!same) {
        *changed = 1;
        F(U32, s, shadow) = F(U32, s, cur);
        F(U32, s, shadow + 8) = F(U32, s, cur + 8);
        F(U32, s, shadow + 4) = F(U32, s, cur + 4);
    }
}
// Emitter parameter block (s): every editable value has a shadow copy right behind it (floats and ints at
// +0x1c..+0x80 and +0xcc/+0xd4, three vectors at +0x84/+0x9c/+0xb4). The shadows are brought up to date and, when
// anything changed, every emitter using the block (list s+8: {emitter, ?, next}) is refreshed.
extern "C" void fn_800A0490(char* s)
{
    int changed = 0;
    SyncF(s, 0x1c, &changed);
    SyncF(s, 0x24, &changed);
    SyncI(s, 0x2c, &changed);
    SyncF(s, 0x34, &changed);
    SyncF(s, 0x3c, &changed);
    SyncF(s, 0x44, &changed);
    SyncF(s, 0x4c, &changed);
    SyncF(s, 0x54, &changed);
    SyncF(s, 0x5c, &changed);
    SyncF(s, 0x64, &changed);
    SyncF(s, 0x6c, &changed);
    SyncI(s, 0x74, &changed);
    SyncI(s, 0x7c, &changed);
    SyncV(s, 0x84, &changed);
    SyncV(s, 0x9c, &changed);
    SyncV(s, 0xb4, &changed);
    SyncF(s, 0xcc, &changed);
    SyncF(s, 0xd4, &changed);
    if (changed != 0) {
        for (char* n = F(GP(char), s, 8); n != 0; n = F(GP(char), n, 8))
            fn_8009D3D8(F(GP(char), n, 0));
    }
}
