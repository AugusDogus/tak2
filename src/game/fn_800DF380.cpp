#include "port/types.h"
extern "C" char lbl_803666E0[];
extern "C" char lbl_803666C0[];
extern "C" char lbl_80366788[];
extern "C" void CSimple__dtor(char*, int);
extern "C" void fn_800DF380(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803666E0; PORT_F(GP(char), p, 0x1ac) = lbl_803666C0; PORT_F(GP(char), p, 0x30) = lbl_80366788; CSimple__dtor(p, f); }
