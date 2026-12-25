#include "port/types.h"
extern "C" {
void fn_8011E288(void*, int);
}
extern "C" void WeaponShow(void* a) { fn_8011E288(a, 1); }
