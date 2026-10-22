// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" void fn_80147678(char* p) { switch (PORT_F(S32, p, 0xf4)) { case 3: case 9: if (PORT_F(S32, p, 0xfc)) PORT_F(S32, p, 0xf8) = 0; break; case 1: case 2: case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 13: break; default: break; } }
