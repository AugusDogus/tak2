#include "port/types.h"
extern "C" float CPath_GetLength(char*);
extern "C" void fn_800FF80C(char* p) { char* q = PORT_F(GP(char), p, 0x40); if (q) PORT_F(F32, p, 0x18) = CPath_GetLength(q); }
