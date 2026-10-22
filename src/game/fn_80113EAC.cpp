#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5E5C[];
extern "C" S32 lbl_80407070;
extern "C" int fn_80113EAC(char* p, S32* q) { if ((q[0] & lbl_803C5E5C[0].m) == lbl_803C5E5C[0].v) return lbl_80407070; return PORT_F(S32, p, 0x128); }
