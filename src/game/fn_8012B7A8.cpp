#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" F32 lbl_803D527C[];
extern "C" int fn_8011A730(char*);
extern "C" void fn_8012BAB0(char*);
extern "C" void fn_8012BB9C(char*, int);
static inline bool Both(char* q) { bool r = false; if (PORT_F(S32, q, 0x2824) && PORT_F(S32, q, 0x2850)) r = true; return r; }
extern "C" void fn_8012B7A8(char* p) { if (Both(PORT_F(GP(char), p, 0xf0))) return; if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x282c) == PORT_F(S32, lbl_80404F64, 0x38ec)) return; if (PORT_F(S32, p, 0x31c)) { PORT_F(F32, p, 0x2ec) = lbl_803D527C[0]; fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8)); fn_8012BAB0(p); } else fn_8012BB9C(p, 0); }
