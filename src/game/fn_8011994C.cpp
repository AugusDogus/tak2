#include "port/types.h"
extern "C" void fn_8011994C(char* p, int a, int b, int c) { PORT_F(S32, p, 4) = a; int f = 0; if (b && a) f = 1;
PORT_F(S32, p, 8) = f; PORT_F(S32, p, 0xc) = f; PORT_F(S32, p, 0x10) = c;
}
