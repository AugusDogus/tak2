#include "port/types.h"
extern "C" void fn_8011BDD8(char*, int);
extern "C" void fn_8011B954(char*);
extern "C" int fn_8011B8B0(char* p) { int n = PORT_F(S32, p, 0x1b0); if (n) { if (!(PORT_F(U32, PORT_F(GP(char), p, 0x1a4), n * 0xd0) & 2)) { fn_8011BDD8(p, 0); return 0; } fn_8011B954(p); } return 1; }
