#include "port/types.h"
extern "C" char lbl_8037F4F8[];
extern "C" char lbl_80345390[];
extern "C" S32 lbl_80405730;
extern "C" void CTextItem_dtor(char*, int);
extern "C" void TakFreeCamera__dtor(char* p, int f) { PORT_F(GP(char), p, 0xc) = lbl_8037F4F8; lbl_80405730 = 0; CTextItem_dtor(p + 0x21c, 2); CTextItem_dtor(p + 0x30, 2); PORT_F(GP(char), p, 0xc) = lbl_80345390; if (f & 1) delete p; }
