#include "port/types.h"
extern "C" void fn_8011507C(int, int, int);
extern "C" void fn_8016C4E8(char* p, int a) { fn_8011507C(PORT_F(S32, p, 0), 1, a); }
