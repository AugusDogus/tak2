#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" F32 lbl_80365638[];
extern "C" F32 lbl_8036563C[];
extern "C" char lbl_80353EA4[];
extern "C" void fn_80167D8C(char*, char*, int, float);
static inline bool On(char* c) { bool r = true; if (!PORT_F(S32, c, 4)) r = false; return r; }
extern "C" void fn_80169C08(char* p) { char* q = PORT_F(GP(char), p, 0xf0); char* c = PORT_F(GP(char), q, 0x34c); if (On(c)) return; if (PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4) != 8) return; float v = PORT_F(F32, c, 0xa4); if (__builtin_fabsf(v) < lbl_80365638[0]) return; if (PORT_F(F32, p, 0x18c) < v) return; float k = lbl_8036563C[0]; PORT_F(F32, p, 0x18c) = k; fn_80167D8C(q, lbl_80353EA4, 0x5a00, k); }
