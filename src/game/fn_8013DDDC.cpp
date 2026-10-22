#include "port/types.h"
extern "C" char* fn_8010F4E0(char*);
extern "C" int fn_8013DDDC(char* p) { char* q = fn_8010F4E0(PORT_F(GP(char), p, 0)); if (q) return PORT_F(S32, q, 0x98); return 0; }
