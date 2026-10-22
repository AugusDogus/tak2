#include "port/types.h"
extern "C" char lbl_803C5E0C[];
extern "C" char lbl_80367F00[];
extern "C" char lbl_80367FA8[];
extern "C" char lbl_80367E30[];
extern "C" char lbl_80367FC8[];
extern "C" void fn_801E2090(char*, char*);
extern "C" char* fn_800A5E60(char* p) { fn_801E2090(p, lbl_803C5E0C); PORT_F(GP(char), p, 0x190) = lbl_80367F00; PORT_F(GP(char), p, 0x1ac) = lbl_80367FA8; PORT_F(GP(char), p, 0x4ac) = lbl_80367E30; PORT_F(GP(char), p, 0x30) = lbl_80367FC8; return p; }
