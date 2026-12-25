#include "port/types.h"
extern "C" char lbl_803C5DAC[];
extern "C" char lbl_80369518[];
extern "C" char lbl_803694F8[];
extern "C" char CPlant__vtable[];
extern "C" const S32 lbl_8040706C;
extern "C" int fn_80201DFC(char*, char*);
extern "C" char* CPlant__ctor(char* p) { fn_80201DFC(p, lbl_803C5DAC); PORT_F(GP(char), p, 0x190) = lbl_80369518; PORT_F(GP(char), p, 0x1ac) = lbl_803694F8; PORT_F(GP(char), p, 0x30) = CPlant__vtable; PORT_F(S32, p, 0x40c) = 0; PORT_F(S32, p, 0x128) = lbl_8040706C; return p; }
