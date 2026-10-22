#include "port/types.h"
extern "C" void fn_8011C064(char*, int, int, int);
extern "C" void fn_8011BDD8(char*, int);
extern "C" void fn_8011A864(char* p) { int s = PORT_F(S32, p, 0x1b0); if (s == 2 || s == 1 || s == 5) fn_8011C064(p, PORT_F(S32, p, 0x1b0), PORT_F(S32, p, 0x1b4), 1); else fn_8011BDD8(p, 0); PORT_F(S32, p, 0x1b8) = 0; PORT_F(S32, p, 0x1e8) = 0; PORT_F(S32, p, 0x1f8) = 0; PORT_F(S32, p, 0x20c) = 0; }
