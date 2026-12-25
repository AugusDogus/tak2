#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void Script__PushVariable(void* o, int i, int n);
int ts_PopString(void* o, int i, S32* out);
}
extern "C" int ScriptGetVariableString(void* o, int i, int n, S32* out)
{
    Script__PushVariable(o, i, n);
    return ts_PopString(o, i, out);
}
