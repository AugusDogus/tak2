#include "port/types.h"
struct P3 { S32 x, y, z; };
extern "C" char kClass_Pickup[];
extern "C" char lbl_8036DD90[];
extern "C" char lbl_8036DD70[];
extern "C" char lbl_8036DCA0[];
extern "C" char CPickup__vtable[];
extern "C" int fn_801E43F0(char*, char*);
extern "C" void fn_8009A810(char*, int);
extern "C" void fn_8020206C(char*, int);
extern "C" void fn_80099C5C(char*);
extern "C" char* fn_80099BA8(char* p, int a, P3* v) { fn_801E43F0(p, kClass_Pickup); PORT_F(GP(char), p, 0x190) = lbl_8036DD90; PORT_F(GP(char), p, 0x1ac) = lbl_8036DD70; PORT_F(GP(char), p, 0x4ac) = lbl_8036DCA0; PORT_F(GP(char), p, 0x30) = CPickup__vtable; PORT_F(S32, p, 0x5d8) = -1; fn_8009A810(p, a); PORT_F(P3, p, 0x34) = *v; fn_8020206C(p, a); fn_80099C5C(p); return p; }
