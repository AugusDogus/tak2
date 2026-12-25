#include "port/types.h"
extern "C" {
void CEnemy_SetState(void*, int);
}
extern "C" void fn_800D0530(void* a) { CEnemy_SetState(a, 5); }
