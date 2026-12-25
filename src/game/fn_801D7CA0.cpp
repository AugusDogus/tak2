#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
int Skeleton__FindBoneByName(int tbl, S32* out, char* name);
void fn_802AD470(int h, float v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Looks the name argument up in the entry's table (+0x80 block, +0xc) and sets the found item to the float argument.
extern "C" void Actor__SetBoneScale(char* o, int ch)
{
    int own;
    int item;
    float v = ts_PopFloat(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    Skeleton__FindBoneByName(PORT_F(S32, PORT_F(char*, e, 0x80), 0xc), &item, name);
    fn_802AD470(item, v);
    if (own && name) Heap_DeleteArray(name);
}
