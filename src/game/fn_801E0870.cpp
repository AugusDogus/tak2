#include "port/types.h"
extern "C" {
extern char gDataPath[];
char* ts_PopString(void* o, int ch, S32* own);
char* NamedPoint__FindByName(char* reg, const char* name, int kind);
void ts_PushInt(void* o, int ch, char* v);
}
// Sets the channel to the registry object named by the name argument.
extern "C" void GetNamedPointFromName(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    ts_PushInt(o, ch, NamedPoint__FindByName(gDataPath, name, 0));
}
