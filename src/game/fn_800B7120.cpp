#include "port/types.h"
extern "C" int fn_800B7120(char* p) { int x = PORT_F(S32, p, 0x898); if (x != 0) { if (x != 5) return 1; } return 0; }
