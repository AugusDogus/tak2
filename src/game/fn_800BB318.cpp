#include "port/types.h"
extern "C" {
void CEnemy_SetState(void*, int);
}
extern "C" void fn_800BB318(void* a) { CEnemy_SetState(a, 7); }
