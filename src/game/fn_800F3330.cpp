#include "port/types.h"
extern "C" char lbl_803C5E4C[];
extern "C" char lbl_8036B758[];
extern "C" char lbl_8036B800[];
extern "C" char lbl_8036B688[];
extern "C" char lbl_8036B820[];
extern "C" void fn_801E43F0(char*, char*);
extern "C" char* fn_800F3330(char* p) { fn_801E43F0(p, lbl_803C5E4C); PORT_F(GP(char), p, 0x190) = lbl_8036B758; PORT_F(GP(char), p, 0x1ac) = lbl_8036B800; PORT_F(GP(char), p, 0x4ac) = lbl_8036B688; PORT_F(GP(char), p, 0x30) = lbl_8036B820; for (int i = 0; i < 4; i++) { } return p; }
