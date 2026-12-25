#include "port/types.h"
extern "C" { int fn_802ABC80(int b, int c, int d); }
extern "C" int fn_8011501C(int a, int b, int c, int d) { fn_802ABC80(b, c, d); }
