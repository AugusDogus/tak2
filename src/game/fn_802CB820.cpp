#include "port/types.h"
extern "C" {
void BaseMenu__Activate(int);
}
extern "C" void fn_802CB820(int pa3) { BaseMenu__Activate(pa3); }
