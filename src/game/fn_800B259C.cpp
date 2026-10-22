#include "port/types.h"
extern "C" int fn_800B259C(char* p) { int r = PORT_F(S32, p, 0x604) != 0; PORT_F(S32, p, 0x608) = 1; return r; }
