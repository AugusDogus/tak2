#include "port/types.h"
extern "C" F32 lbl_80360020[];
extern "C" void fn_80119D18(char* p, F32* a, F32* b) { if (PORT_F(S32, p, 8)) { *a = PORT_F(F32, PORT_F(GP(char), p, 4), 4); *b = PORT_F(F32, PORT_F(GP(char), p, 4), 8); } else { float k = lbl_80360020[0]; *a = k; *b = k; } }
