#include "port/types.h"
extern "C" char lbl_803C5E1C[];
extern "C" char lbl_80369B18[];
extern "C" char lbl_80369AF8[];
extern "C" char lbl_80369A28[];
extern "C" char CTriggerBox__vtable[];
extern "C" int fn_801E2090(char*, char*);
extern "C" char* CTriggerBox__ctor(char* p) { fn_801E2090(p, lbl_803C5E1C); PORT_F(GP(char), p, 0x190) = lbl_80369B18; PORT_F(GP(char), p, 0x1ac) = lbl_80369AF8; PORT_F(GP(char), p, 0x4ac) = lbl_80369A28; PORT_F(GP(char), p, 0x30) = CTriggerBox__vtable; PORT_F(S32, p, 0x520) = 1; PORT_F(S32, p, 0x544) = 0; PORT_F(S32, p, 0x4f4) = 0; PORT_F(S32, p, 0x53c) = 0; PORT_F(S32, p, 0x538) = 0; PORT_F(S32, p, 0x540) = 0; return p; }
