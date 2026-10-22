#include "port/types.h"
extern "C" void fn_800862D4(char*, int);
extern "C" void fn_80086358(char*, int);
extern "C" void fn_8011E590(char* p, int a, int b) { char* q = p + 0x50; fn_800862D4(q, a); fn_80086358(q, a); PORT_F(S32, p, 0x3a4) = b; }
