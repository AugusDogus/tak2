#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void ts_PushFloat(void* o, int i, float v);
void Script__PopToVariable(void* o, int i, int n);
}
extern "C" void ts_SetVarFloat(void* o, int i, int n, float v)
{
    ts_PushFloat(o, i, v);
    Script__PopToVariable(o, i, n);
}
