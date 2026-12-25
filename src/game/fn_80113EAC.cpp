#include "port/types.h"
struct M { S32 v, m; };
extern "C" M kClass_Pickup[];
extern "C" S32 lbl_80407070;
extern "C" int fn_80113EAC(char* p, S32* q) { if ((q[0] & kClass_Pickup[0].m) == kClass_Pickup[0].v) return lbl_80407070; return PORT_F(S32, p, 0x128); }
