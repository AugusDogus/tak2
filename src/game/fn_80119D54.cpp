#include "port/types.h"
extern "C" F32 lbl_80360024[];
extern "C" void fn_80119D54(char* p, F32* a, F32* b) { if (PORT_F(S32, p, 0xc)) { char* q = PORT_F(GP(char), PORT_F(GP(char), p, 4), 0); *a = PORT_F(S32, q, 0xdc) ? (float)PORT_F(F32, q, 0xa4) : (float)lbl_80360024[0]; *b = PORT_F(S32, q, 0xdc) ? (float)PORT_F(F32, q, 0xa8) : (float)lbl_80360024[0]; } else { float k = lbl_80360024[0]; *a = k; *b = k; } }
