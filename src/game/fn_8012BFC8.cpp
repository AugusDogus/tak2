#include "port/types.h"
extern "C" int fn_8011A8E0(char*, int);
extern "C" void fn_8012BF34(char*);
extern "C" void fn_8012BF38(char*);
extern "C" void fn_8012BFC8(char* p) { if (fn_8011A8E0(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), -1)) { fn_8012BF34(p); fn_8012BF38(p); } }
