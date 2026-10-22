#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
S32 fn_80150A28(char*);                  // current sub-state id
void fn_80150A48(char*, S32);            // set sub-state
void fn_801506D8(char*);
}
struct State { char pad[4]; VS7(a) virtual void Reset(); };   // +0x40
// Floating (swim) state snapshot: copies the state's motion fields into a 0x84-byte record (six vectors, eleven
// floats, the sub-state id, two words and five flags packed into the top bits of +0x80) or restores them from it
// (after the state's Reset virtual), then refreshes with fn_801506D8.
extern "C" void fn_801506F8(char* s, char* rec, S32 save)
{
    if (save != 0) {
        F(U32, rec, 0x0) = F(U32, s, 0x570);
        F(U32, rec, 0x4) = F(U32, s, 0x574);
        F(U32, rec, 0x8) = F(U32, s, 0x578);
        F(U32, rec, 0xc) = F(U32, s, 0x580);
        F(U32, rec, 0x10) = F(U32, s, 0x584);
        F(U32, rec, 0x14) = F(U32, s, 0x588);
        F(U32, rec, 0x18) = F(U32, s, 0x594);
        F(U32, rec, 0x1c) = F(U32, s, 0x598);
        F(U32, rec, 0x20) = F(U32, s, 0x59c);
        F(U32, rec, 0x24) = F(U32, s, 0x5a0);
        F(U32, rec, 0x28) = F(U32, s, 0x5a4);
        F(U32, rec, 0x2c) = F(U32, s, 0x5a8);
        F(U32, rec, 0x30) = F(U32, s, 0x5e4);
        F(U32, rec, 0x34) = F(U32, s, 0x5e8);
        F(U32, rec, 0x38) = F(U32, s, 0x5ec);
        F(U32, rec, 0x3c) = F(U32, s, 0x5f8);
        F(U32, rec, 0x40) = F(U32, s, 0x5fc);
        F(U32, rec, 0x44) = F(U32, s, 0x600);
        F(F32, rec, 0x48) = F(F32, s, 0xac);
        F(F32, rec, 0x4c) = F(F32, s, 0x56c);
        F(F32, rec, 0x50) = F(F32, s, 0x58c);
        F(F32, rec, 0x54) = F(F32, s, 0x590);
        F(F32, rec, 0x58) = F(F32, s, 0x5ac);
        F(F32, rec, 0x5c) = F(F32, s, 0x5cc);
        F(F32, rec, 0x60) = F(F32, s, 0x5d0);
        F(F32, rec, 0x64) = F(F32, s, 0x5d4);
        F(F32, rec, 0x68) = F(F32, s, 0x5d8);
        F(F32, rec, 0x6c) = F(F32, s, 0x5dc);
        F(F32, rec, 0x70) = F(F32, s, 0x5f0);
        F(S32, rec, 0x74) = fn_80150A28(s);
        F(U32, rec, 0x78) = F(U32, s, 0x560);
        F(U32, rec, 0x7c) = F(U32, s, 0x564);
        F(U32, rec, 0x80) = (F(U32, rec, 0x80) & ~(1u << 31)) | ((F(U32, s, 0x568) & 1) << 31);
        F(U32, rec, 0x80) = (F(U32, rec, 0x80) & ~(1u << 30)) | ((F(U32, s, 0x57c) & 1) << 30);
        F(U32, rec, 0x80) = (F(U32, rec, 0x80) & ~(1u << 29)) | ((F(U32, s, 0x5b0) & 1) << 29);
        F(U32, rec, 0x80) = (F(U32, rec, 0x80) & ~(1u << 28)) | ((F(U32, s, 0x5b4) & 1) << 28);
        F(U32, rec, 0x80) = (F(U32, rec, 0x80) & ~(1u << 27)) | ((F(U32, s, 0x5b8) & 1) << 27);
    } else {
        ((State*)s)->Reset();
        fn_80150A48(s, F(S32, rec, 0x74));
        F(U32, s, 0x570) = F(U32, rec, 0x0);
        F(U32, s, 0x574) = F(U32, rec, 0x4);
        F(U32, s, 0x578) = F(U32, rec, 0x8);
        F(U32, s, 0x580) = F(U32, rec, 0xc);
        F(U32, s, 0x584) = F(U32, rec, 0x10);
        F(U32, s, 0x588) = F(U32, rec, 0x14);
        F(U32, s, 0x594) = F(U32, rec, 0x18);
        F(U32, s, 0x598) = F(U32, rec, 0x1c);
        F(U32, s, 0x59c) = F(U32, rec, 0x20);
        F(U32, s, 0x5a0) = F(U32, rec, 0x24);
        F(U32, s, 0x5a4) = F(U32, rec, 0x28);
        F(U32, s, 0x5a8) = F(U32, rec, 0x2c);
        F(U32, s, 0x5e4) = F(U32, rec, 0x30);
        F(U32, s, 0x5e8) = F(U32, rec, 0x34);
        F(U32, s, 0x5ec) = F(U32, rec, 0x38);
        F(U32, s, 0x5f8) = F(U32, rec, 0x3c);
        F(U32, s, 0x5fc) = F(U32, rec, 0x40);
        F(U32, s, 0x600) = F(U32, rec, 0x44);
        F(F32, s, 0xac) = F(F32, rec, 0x48);
        F(F32, s, 0x56c) = F(F32, rec, 0x4c);
        F(F32, s, 0x58c) = F(F32, rec, 0x50);
        F(F32, s, 0x590) = F(F32, rec, 0x54);
        F(F32, s, 0x5ac) = F(F32, rec, 0x58);
        F(F32, s, 0x5cc) = F(F32, rec, 0x5c);
        F(F32, s, 0x5d0) = F(F32, rec, 0x60);
        F(F32, s, 0x5d4) = F(F32, rec, 0x64);
        F(F32, s, 0x5d8) = F(F32, rec, 0x68);
        F(F32, s, 0x5dc) = F(F32, rec, 0x6c);
        F(F32, s, 0x5f0) = F(F32, rec, 0x70);
        F(U32, s, 0x560) = F(U32, rec, 0x78);
        F(U32, s, 0x564) = F(U32, rec, 0x7c);
        F(U32, s, 0x568) = (F(U32, rec, 0x80) >> 31) & 1;
        F(U32, s, 0x57c) = (F(U32, rec, 0x80) >> 30) & 1;
        F(U32, s, 0x5b0) = (F(U32, rec, 0x80) >> 29) & 1;
        F(U32, s, 0x5b4) = (F(U32, rec, 0x80) >> 28) & 1;
        F(U32, s, 0x5b8) = (F(U32, rec, 0x80) >> 27) & 1;
    }
    fn_801506D8(s);
}
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=1 PPC_POKE=a1+0x568=1,a1+0x57c=0,a1+0x5b0=1,a1+0x5b4=3,a1+0x5b8=0,a2+0x80=0x07ffffff
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=0 PPC_POKE=a2+0x80=0xa8000001
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=0 PPC_POKE=a2+0x80=0x50000000
