#include "port/types.h"
extern "C" const F32 lbl_8035F39C[];
extern "C" char FlexibleCamera__vtable[];
extern "C" char lbl_80345390[];
extern "C" void fn_80106D1C(char*, int, float);
extern "C" void FlexibleCamera__dtor(char* p, int f) { PORT_F(GP(char), p, 0xc) = FlexibleCamera__vtable; fn_80106D1C(p, 0xc, lbl_8035F39C[0]); if (PORT_F(GP(char), p, 0x9c)) delete PORT_F(GP(char), p, 0x9c); if (PORT_F(GP(char), p, 0x10)) delete PORT_F(GP(char), p, 0x10); PORT_F(GP(char), p, 0xc) = lbl_80345390; if (f & 1) delete p; }
