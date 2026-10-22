#include "port/types.h"
extern "C" char lbl_803C5DCC[];
extern "C" char lbl_803681D0[];
extern "C" char lbl_803681B0[];
extern "C" char lbl_80368278[];
extern "C" void fn_80201DFC(char*, char*);
extern "C" char* fn_800A70F8(char* p) { fn_80201DFC(p, lbl_803C5DCC); PORT_F(GP(char), p, 0x190) = lbl_803681D0; PORT_F(GP(char), p, 0x1ac) = lbl_803681B0; PORT_F(GP(char), p, 0x30) = lbl_80368278; return p; }
