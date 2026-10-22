#include "port/types.h"
extern "C" GP(char) lbl_8040505C;
extern "C" void fn_8029F9D8(char*);
extern "C" void fn_800981F4(void) { char* o = lbl_8040505C; if (o) { GP(char)* h = (GP(char)*)(o + 0x30); int n = 2; do { fn_8029F9D8(*h++); } while (--n); delete o; lbl_8040505C = 0; } }
