#include "port/types.h"
extern "C" void fn_8011B8B0(char*, int);
extern "C" int fn_80146D00(char*, int);
extern "C" int fn_80130930(char* p) { fn_8011B8B0(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0); return fn_80146D00(PORT_F(GP(char), p, 0) + 0x115c, 7); }
