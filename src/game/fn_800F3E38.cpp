#include "port/types.h"
extern "C" F32 lbl_8035EBC8[];
extern "C" float CPath_GetLength(char*);
extern "C" void fn_8023BFA4(char*);
extern "C" void fn_800F3E38(char* p) { float r = CPath_GetLength(PORT_F(GP(char), p, 0x410)) - lbl_8035EBC8[0]; if (!(PORT_F(F32, p, 0x698) < r)) PORT_F(S32, p, 0x67c) = 1; fn_8023BFA4(p); }
