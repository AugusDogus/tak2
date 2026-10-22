#include "port/types.h"
extern "C" char lbl_803C5DDC[];
extern "C" char lbl_803697B0[];
extern "C" char lbl_80369790[];
extern "C" char lbl_80369858[];
extern "C" void fn_80201DFC(char*, char*);
extern "C" char* fn_800AC0BC(char* p) { fn_80201DFC(p, lbl_803C5DDC); PORT_F(GP(char), p, 0x190) = lbl_803697B0; PORT_F(GP(char), p, 0x1ac) = lbl_80369790; PORT_F(GP(char), p, 0x30) = lbl_80369858; return p; }
