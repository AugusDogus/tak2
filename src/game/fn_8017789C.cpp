#include "port/types.h"
extern "C" char* fn_80066874(void);
extern "C" int fn_8017789C(void) { switch (PORT_F(S32, PORT_F(GP(char), fn_80066874(), 0x3a0), 4)) { case 0x19: case 0x1a: case 0x1b: return 1; } return 0; }
