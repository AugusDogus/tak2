#include "port/types.h"
extern "C" char* fn_801785D4(char*);
extern "C" void fn_80178570(char* p, float d) { char* r = fn_801785D4(p); if (r) { PORT_F(F32, r, 4) = PORT_F(F32, r, 4) + d; PORT_F(F32, r, 0x14) = PORT_F(F32, p, 0x14); PORT_F(F32, r, 0x18) = PORT_F(F32, p, 0x18); PORT_F(F32, r, 0x1c) = PORT_F(F32, p, 0x1c); } }
