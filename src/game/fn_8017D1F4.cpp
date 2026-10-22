#include "port/types.h"
extern "C" int fn_802ABEEC(char*, int);
extern "C" int fn_8017D1F4(char* p) { short s = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (PORT_F(S32, p, 0x164) && (s & 0xff00) == 0x5b00) return (U8)s == 1; return 0; }
