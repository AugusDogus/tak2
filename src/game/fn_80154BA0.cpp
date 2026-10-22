#include "port/types.h"
extern "C" F32 lbl_803641C4[];
extern "C" F32 lbl_803D527C[];
extern "C" void fn_80154BA0(char* p) { if (!(lbl_803D527C[0] < PORT_F(F32, p, 0x118) + lbl_803641C4[0])) PORT_F(S32, p, 0x114) = 1; }
