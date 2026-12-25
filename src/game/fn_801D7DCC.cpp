#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
int CActor_GetBoneMatrix(char* g, char* name, unsigned char* out);
void fn_8023BD50(char* g, int a, int b);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// As Actor__ShowBone on the entry of the channel (ts_PopActor) instead of the owner's block.
extern "C" void Actor__ShowBoneForActor(char* o, int ch)
{
    int own;
    unsigned char b;
    int a = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* g = ts_PopActor(o, ch, 0);
    CActor_GetBoneMatrix(g, name, &b);
    fn_8023BD50(g, b, a == 1);
    if (own && name) Heap_DeleteArray(name);
}
