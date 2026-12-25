#include "port/types.h"
struct M { S32 v, m; };
extern "C" M kClass_Protagonist[];
extern "C" int fn_800AA430(char*);
extern "C" int fn_800ABC88(char* p, S32* q) { if (PORT_F(S32, p, 0x520) && (q[0] & kClass_Protagonist[0].m) == kClass_Protagonist[0].v && fn_800AA430(p) != 1) return 1; return 0; }
