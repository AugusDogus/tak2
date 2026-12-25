#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA24[];
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
int Skeleton__FindBoneByName(int tbl, S32* out, char* name);
int fn_80286054(char* n2, char* e, int item, float f1, float f2);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates an object from two names: the first selects an item of the entry's table, the second names the object; the handle goes to the channel.
extern "C" void OtherActorCreateAttacher(char* o, int ch)
{
    int own1;
    int own2;
    int item;
    char* e = ts_PopActor(o, ch, 0);
    char* n1 = ts_PopString(o, ch, &own1);
    char* n2 = ts_PopString(o, ch, &own2);
    Skeleton__FindBoneByName(PORT_F(S32, PORT_F(char*, e, 0x80), 0xc), &item, n1);
    int h = fn_80286054(n2, e, item, lbl_8037CA24[0], lbl_8037CA24[0]);
    ts_PushInt(o, ch, h);
    if (own2 && n2) Heap_DeleteArray(n2);
    if (own1 && n1) Heap_DeleteArray(n1);
}
