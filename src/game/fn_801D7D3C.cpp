#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int CActor_GetBoneMatrix(char* g, char* name, unsigned char* out);
void fn_8023BD50(char* g, int a, int b);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Looks the name argument up in the owner's block and sets the found entry's flag to (channel value == 1).
extern "C" void Actor__ShowBone(char* o, int ch)
{
    int own;
    unsigned char b;
    int a = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    CActor_GetBoneMatrix(g, name, &b);
    fn_8023BD50(g, b, a == 1);
    if (own && name) Heap_DeleteArray(name);
}
