#include "port/types.h"
extern "C" void fn_800A8400(char*);
extern "C" void fn_800A94A4(char* p) { if (PORT_F(S32, p, 0x4f0)) { PORT_F(S32, p, 0x4f0) = 0; fn_800A8400(p); } }
