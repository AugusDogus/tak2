#include "port/types.h"
extern "C" void fn_8011507C(int, int, int);
extern "C" void GetBoardWallOrientation(char* p, int a) { fn_8011507C(PORT_F(S32, p, 0), 1, a); }
