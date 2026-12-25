#include "port/types.h"
extern "C" F32 lbl_80360940[];
extern "C" GP(char) lbl_80404EDC;
extern "C" int fn_8012A23C(char*);
extern "C" void fn_8005559C(char*, int, float, int);
extern "C" void fn_80123828(char* p) { int m = 0; float k = lbl_80360940[0]; if (fn_8012A23C(PORT_F(GP(char), p, 0xf0))) { char* q = PORT_F(GP(char), p, 0); if (PORT_F(S32, q, 0x5ba0) && PORT_F(S32, q, 0x5ba4)) m = 0x2a; } fn_8005559C(lbl_80404EDC + 0x516c, m, k, 0); }
