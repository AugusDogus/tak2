#include "port/types.h"
extern "C" void fn_800E53F0(char* p, int v) { if (!v) return; S32* ids = (S32*)(p + 0x2bd4); S32* cnt = (S32*)(p + 0x2be4); int i = 0; if (ids[0] == v) { cnt[0]++; } else { for (;;) { if (!ids[i]) { ids[i] = v; cnt[i]++; break; } i++; if (i > 3) break; if (ids[i] == v) { cnt[i]++; break; } } } if (cnt[i] > PORT_F(S32, p, 0x2bf4)) { PORT_F(S32, p, 0x2bf8) = i; PORT_F(S32, p, 0x2bf4) = cnt[i]; } }
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=0,a1+0x2bd8=0
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=1,a1+0x2bd8=7
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=7
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=1,a1+0x2bd8=2,a1+0x2bdc=3,a1+0x2be0=4
