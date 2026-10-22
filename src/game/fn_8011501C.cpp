#include "port/types.h"
extern "C" { void fn_802ABC80(int b, int c, int d); }
extern "C" void fn_8011501C(int a, int b, int c, int d) { fn_802ABC80(b, c, d); }
