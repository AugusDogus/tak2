#include "port/types.h"
extern "C" void fn_8009FC10(char* p, int f) { char* a = (*(GP(char)*)(p + 0)); if (a) PORT_F(S32, a, 4) = PORT_F(S32, p, 4); char* b = PORT_F(GP(char), p, 4); if (b) PORT_F(S32, b, 0) = PORT_F(S32, p, 0); char* n = PORT_F(GP(char), p, 8); while (n) { char* x = n; char* t1 = PORT_F(GP(char), n, 8); delete x; n = t1;  } if (f & 1) delete p; }
// ppcdiff-plain: off random node lists do not terminate
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0 PPC_ARGS=a2=1
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0 PPC_ARGS=a2=0
// ppcdiff-run: PPC_POKE=a1+8=0x92000000,0x92000008=0 PPC_ARGS=a2=1
// ppcdiff-run: PPC_POKE=a1+8=0x92000000,0x92000008=0x92000100,0x92000108=0 PPC_ARGS=a2=0
