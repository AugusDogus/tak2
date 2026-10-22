#include "port/types.h"
extern "C" int fn_80184518(char* p, S32* q, int save) { if (save) *q = PORT_F(S32, p, 0x9a4); else PORT_F(S32, p, 0x9a4) = *q; return 4; }
