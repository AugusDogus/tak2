#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void ts_PushInt(void* o, int i, int v);
void Script__PopToVariable(void* o, int i, int n);
}
extern "C" void ts_SetVarInt(void* o, int i, int n, int v)
{
    ts_PushInt(o, i, v);
    Script__PopToVariable(o, i, n);
}
