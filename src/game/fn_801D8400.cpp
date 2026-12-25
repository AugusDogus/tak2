#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
char* fn_801F8C04(void* p);
int strcmp(const char* a, const char* b);
void ts_PushInt(void* o, int ch, int v);
void Heap_Delete(void* p);   // operator delete
}
// Sets the channel to 1 when the owner's current name equals the name argument (case-insensitive), else 0.
extern "C" void Actor__IsOnSurfaceType(char* o, int ch)
{
    int own;
    int r = 0;
    char* name = ts_PopString(o, ch, &own);
    char* cur = fn_801F8C04(PORT_F(char*, o, 0xc8));
    if (cur) r = strcmp(cur, name) == 0;
    ts_PushInt(o, ch, r);
    if (own) Heap_Delete(name);
}
