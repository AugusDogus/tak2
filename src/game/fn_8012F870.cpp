#include "port/types.h"
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_8012F3AC(char*);
extern "C" void fn_8012F870(char* p) { short s = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (s == 0x101 || s == 0x7202) fn_8012F3AC(p); }
