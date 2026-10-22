#include "port/types.h"
extern "C" void fn_8010F194(char*, int);
extern "C" char* fn_8011E76C(char* p) { fn_8010F194(PORT_F(GP(char), p, 0), 0); return p + 0xc; }
