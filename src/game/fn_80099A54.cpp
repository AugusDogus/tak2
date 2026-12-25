#include "port/types.h"
extern "C" char kClass_Pickup[];
extern "C" char lbl_8036DD90[];
extern "C" char lbl_8036DD70[];
extern "C" char lbl_8036DCA0[];
extern "C" char CPickup__vtable[];
extern "C" int fn_801E43F0(char*, char*);
extern "C" void fn_80099C5C(char*);
extern "C" char* CPickup__ctor(char* p) { fn_801E43F0(p, kClass_Pickup); PORT_F(GP(char), p, 0x190) = lbl_8036DD90; PORT_F(GP(char), p, 0x1ac) = lbl_8036DD70; PORT_F(GP(char), p, 0x4ac) = lbl_8036DCA0; PORT_F(GP(char), p, 0x30) = CPickup__vtable; PORT_F(S32, p, 0x5d4) = 0; PORT_F(S32, p, 0x5d8) = -1; fn_80099C5C(p); return p; }
