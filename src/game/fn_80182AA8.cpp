#include "port/types.h"
extern "C" {
void SetLedgeCriteriaGround(int);
}
extern "C" void ScriptThunk_SetLedgeCriteriaGround(int a, int b, int c) { SetLedgeCriteriaGround(c); }
