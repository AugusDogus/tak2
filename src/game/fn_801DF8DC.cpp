#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
int Skeleton__FindBoneByName(int tbl, S32* out, char* name);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to the item the entry's table (+0x80 block, +0xc) holds for the name argument.
extern "C" void GetOtherActorBone(char* o, int ch)
{
    int own;
    int item;
    char* e = ts_PopActor(o, ch, 0);
    char* name = ts_PopString(o, ch, &own);
    Skeleton__FindBoneByName(PORT_F(S32, PORT_F(char*, e, 0x80), 0xc), &item, name);
    ts_PushInt(o, ch, item);
    if (own && name) Heap_DeleteArray(name);
}
