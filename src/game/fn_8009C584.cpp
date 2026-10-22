#include "port/types.h"
extern "C" char lbl_803C5DAC[];
extern "C" char lbl_80369518[];
extern "C" char lbl_803694F8[];
extern "C" char lbl_803695C0[];
extern "C" const S32 lbl_8040706C;
extern "C" void fn_80201DFC(char*, char*);
extern "C" char* fn_8009C584(char* p) { fn_80201DFC(p, lbl_803C5DAC); PORT_F(GP(char), p, 0x190) = lbl_80369518; PORT_F(GP(char), p, 0x1ac) = lbl_803694F8; PORT_F(GP(char), p, 0x30) = lbl_803695C0; PORT_F(S32, p, 0x40c) = 0; PORT_F(S32, p, 0x128) = lbl_8040706C; return p; }
