#include "port/types.h"
extern "C" {
void CEnemy_SetState(void*, int);
}
extern "C" void fn_800BF8B8(void* a) { CEnemy_SetState(a, 1); }
