#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
int strcasecmp(const char* a, const char* b);   // strcmp
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to 1 when the entry's name (+0x94 of its data block, +0x20) equals the name argument.
extern "C" void IsOtherActorThisInstanceName(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    int r = strcasecmp(name, PORT_F(char*, PORT_F(char*, e, 0x80), 0x94) + 0x20) == 0;
    if (own && name) Heap_DeleteArray(name);
    ts_PushInt(o, ch, r);
}
