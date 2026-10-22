#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" char lbl_8035DA7C[];
extern "C" char lbl_803D5340[];
extern "C" void fn_801C0BFC(char*, char*, int);
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
extern "C" void fn_800E7C10(char* p) { char* g = lbl_80404F64; unsigned i = PORT_F(U32, p, 0x2adc); char* pl = i < PORT_F(U32, g, 0x3e4) ? PORT_F(GP(char), g + 0x3dc, i * 4) : 0; fn_801C0BFC(lbl_8035DA7C, p + 0x34, 0); fn_801CA6EC(lbl_803D5340, 0x1002c, 0, p, pl ? pl + 0x194 : 0); }
