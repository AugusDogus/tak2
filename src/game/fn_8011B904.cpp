#include "port/types.h"
extern "C" F32 lbl_80360114[];
extern "C" void fn_8011BC54(char*, int, int, float);
extern "C" void fn_8011C064(char*, int, int, int);
extern "C" void fn_8011B904(char* p, int a, int b) { fn_8011BC54(p, a, b, lbl_80360114[0]); fn_8011C064(p, a, b, 0); }
