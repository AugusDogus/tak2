#include "port/types.h"
extern "C" int fn_8012A23C(char*);
extern "C" void fn_8011F860(char*);
extern "C" void fn_801209BC(char* p) { if (!fn_8012A23C(PORT_F(GP(char), p, 0xf0))) fn_8011F860(p); }
