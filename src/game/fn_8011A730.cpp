#include "port/types.h"
extern "C" F32 lbl_8036005C[];
extern "C" int fn_80119C88(char*);
extern "C" int fn_80119BE8(char*, int);
extern "C" int fn_8011A730(char* p) { char* q = PORT_F(GP(char), p, 0x21c); if (PORT_F(S32, q, 0x6524) <= 0) return 0; if (!PORT_F(S32, p, 0x218)) return 0; if (fn_80119C88(PORT_F(GP(char), q, 0x330))) return 1; if (fn_80119BE8(PORT_F(GP(char), PORT_F(GP(char), p, 0x21c), 0x330), 10)) return 1; if (!(__builtin_fabsf(PORT_F(F32, p, 0x174)) < lbl_8036005C[0])) return 1; return 0; }
