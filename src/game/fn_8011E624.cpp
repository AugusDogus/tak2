#include "port/types.h"
extern "C" {
void fn_8011E528(int);
}
extern "C" void WeaponLaunch(int pa3) { fn_8011E528(pa3); }
