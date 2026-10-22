#include "port/types.h"
extern "C" char lbl_8035A878[];
extern "C" void fn_801B77D8(char*, ...);
extern "C" void fn_80207B1C(char*, char*);
extern "C" void fn_800A6678(char* p, char* o) { int i; GP(char)* a = (GP(char)*)(p + 0x524); for (i = 0; i < PORT_F(S32, p, 0x538); i++) { if (a[i] == o) { fn_801B77D8(lbl_8035A878, PORT_F(GP(char), o, 0x80) + 0xd0, PORT_F(S32, p, 0x538) - 1); if (i < PORT_F(S32, p, 0x538)) { for (; i < PORT_F(S32, p, 0x538) - 1; i++) a[i] = a[i + 1]; PORT_F(S32, p, 0x538)--; } break; } } fn_80207B1C(p, o); }
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=a1+0x538=3,a1+0x524=1,a1+0x528=0x93000000,a1+0x52c=7
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=a1+0x538=3,a1+0x524=1,a1+0x528=2,a1+0x52c=0x93000000
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=a1+0x538=0
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=a1+0x538=2,a1+0x524=1,a1+0x528=2
