#include "port/types.h"
extern "C" int fn_8012A234(char*);
extern "C" char* fn_8012A244(char*);
extern "C" void fn_8011F860(char*);
extern "C" void fn_80120BB4(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x538)) { int f = 0; if (!fn_8012A234(q) || PORT_F(S32, fn_8012A244(PORT_F(GP(char), p, 0xf0)), 0x1fc) == 0x26) f = 1; if (f) fn_8011F860(p); } }
