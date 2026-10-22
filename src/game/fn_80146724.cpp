#include "port/types.h"
extern "C" int fn_80146724(char* p) { char* b = p + 8; if (PORT_F(S32, b, 0xf8) == 0) PORT_F(S32, b, 0xf4) = 0; return PORT_F(S32, b, 0xf4) != 0; }
