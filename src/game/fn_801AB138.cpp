#include "port/types.h"
extern "C" int Controller__IsSoftResetComboHeld(char* p) { char* q = p + 4; int r = 0; if (PORT_F(S32, q, 0x58) && PORT_F(S32, q, 0x60) && PORT_F(S32, q, 0x68) && PORT_F(S32, q, 0x70)) r = 1; return r; }
