#include "port/types.h"
struct S { char pad[0x2bd4]; S32 a[4]; S32 b[4]; S32 c; S32 d; };
extern "C" void fn_800E53F0(S* p, int v) {
if (!v) return; int i; 
  for (i = 0; i < 4; i++) {
    if (p->a[i] == v) { p->b[i]++; break; }
    if (!p->a[i]) { p->a[i] = v; p->b[i]++; break; }
  }
  int n = p->b[i]; if (n > p->c) { p->c = n; p->d = i; }
}
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=0,a1+0x2bd8=0
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=1,a1+0x2bd8=7
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=7
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x2bd4=1,a1+0x2bd8=2,a1+0x2bdc=3,a1+0x2be0=4
