#include "port/types.h"
extern "C" void fn_8011B2A8(char*, float);
extern "C" int fn_8011B0F8(char* p, int m, float v) { if (m || (unsigned)(PORT_F(S32, p, 0x1b8) - 9) > 3) { if (!(v > PORT_F(F32, p, 0x108))) { fn_8011B2A8(p, v); return 1; } fn_8011B2A8(p, PORT_F(F32, p, 0x108)); } return 0; }
