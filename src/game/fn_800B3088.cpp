#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x500=0,a1+0x58c=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x500=0,a1+0x58c=0x40000000
extern "C" F64 lbl_8035BB90[];
extern "C" char lbl_8035BB80[];
extern "C" void fn_801E5BBC(char*, float);
extern "C" void fn_802AB940(char*, int, char*, int);
extern "C" void fn_800D10B4(char*);
static inline int B(int f) { int v = 0; if (f) v = 1; return v; } extern "C" void fn_800B3088(char* p, float dt) { fn_801E5BBC(p, dt); int f = 0; if (PORT_F(S32, p, 0x500) || !(PORT_F(F32, p, 0x58c) <= lbl_8035BB90[0])) f = 1; fn_802AB940(PORT_F(GP(char), p, 0x80), 0, lbl_8035BB80, B(f)); if (!PORT_F(S32, p, 0x824) && PORT_F(S32, p, 0xad4)) fn_800D10B4(p); }
