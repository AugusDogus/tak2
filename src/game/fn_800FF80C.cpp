#include "port/types.h"
extern "C" float fn_8026BB1C(char*);
extern "C" void fn_800FF80C(char* p) { char* q = PORT_F(GP(char), p, 0x40); if (q) PORT_F(F32, p, 0x18) = fn_8026BB1C(q); }
