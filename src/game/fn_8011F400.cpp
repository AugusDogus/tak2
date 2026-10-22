#include "port/types.h"
extern "C" int fn_8012A23C(char*);
extern "C" int fn_8011F400(char* p) { return fn_8012A23C(PORT_F(GP(char), p, 0xf0)) != 0; }
