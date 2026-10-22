#include "port/types.h"
extern "C" void fn_8010F194(char* p, int v) { S32* q = PORT_F(GP(S32), p, 0x330); if (q) *q = v; }
