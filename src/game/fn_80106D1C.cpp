#include "port/types.h"
struct E { S32 a; char r[0x10]; S32 f; char s[4]; };
extern "C" const F32 lbl_8035F3B0[];
extern "C" void fn_801078C8(char*, int);
extern "C" void fn_80106E28(char*, E*, float, float);
extern "C" void fn_80106D1C(char* p, int k, float t) { int i = 0; if (t == lbl_8035F3B0[0]) { while (i < PORT_F(S32, p, 0xa0)) { if (k == 0xc || PORT_F(GP(E), p, 0x9c)[i].a == k) fn_801078C8(p, i); else i++; } } else { for (i = PORT_F(S32, p, 0xa0) - 1; i >= 0; i--) { E* e = &PORT_F(GP(E), p, 0x9c)[i]; if (k == 0xc || e->a == k) { e->f = 1; fn_80106E28(p, e, lbl_8035F3B0[0], t); } } } }

// ppcdiff-plain: off random lists make the remove loop spin (the stubbed remover never shrinks the list)
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0xc,f1=1.0 PPC_POKE=0x925000a0=2,0x9250009c=0x92600000,0x92600000=3,0x9260001c=4,0x8035F3B0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3,f1=1.0 PPC_POKE=0x925000a0=2,0x9250009c=0x92600000,0x92600000=3,0x9260001c=4,0x8035F3B0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=5,f1=1.0 PPC_POKE=0x925000a0=2,0x9250009c=0x92600000,0x92600000=3,0x9260001c=4,0x8035F3B0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=5,f1=0.0 PPC_POKE=0x925000a0=2,0x9250009c=0x92600000,0x92600000=3,0x9260001c=4,0x8035F3B0=0
