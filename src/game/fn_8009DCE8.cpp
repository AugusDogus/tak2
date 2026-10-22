#include "port/types.h"
extern "C" int fn_8009DCE8(char* p) { int r = PORT_F(S32, p, 0x1f8); if (r == -1) { if (PORT_F(S32, p, 0x250) == 0) return 0; return 1; } return r; }
