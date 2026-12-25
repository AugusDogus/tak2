#include "port/types.h"
extern "C" {
void CEnemy_SetState(void*, int);
}
extern "C" void fn_800C1C58(void* a) { CEnemy_SetState(a, 1); }
