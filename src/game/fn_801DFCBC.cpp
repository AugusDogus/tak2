#include "port/types.h"
extern "C" {
extern const char lbl_8037C8B8[];
char* ts_PopString(void* o, int ch, S32* own);
int strcasecmp(const char* a, const char* b);   // strcmp
char* fn_801D5A28(const char* name);
void ts_PushInt(void* o, int ch, char* v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to the global object named by the name argument (0 for an empty/default name).
extern "C" void GetEnvActorFromInstanceName(char* o, int ch)
{
    int own;
    char* r;
    char* name = ts_PopString(o, ch, &own);
    if (name == 0 || strcasecmp(name, lbl_8037C8B8) == 0) {
        r = 0;
    } else {
        r = fn_801D5A28(name);
        if (own) Heap_DeleteArray(name);
    }
    ts_PushInt(o, ch, r);
}
