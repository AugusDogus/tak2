#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
int GetPathMgr(char* e);
int PathManager__FindPath(int a, char* name, int b);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Sub { char d[0xa0]; VS8(a) VS3(b) virtual void SetHandle(int h); };   // slot 11
// Looks up the name argument and hands the result to the entry's sub-object (+0x40c), then links the sub-object back to the entry.
extern "C" void Floater__SetPath(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    int h = PathManager__FindPath(GetPathMgr(e), name, -1);
    ((Sub*)(e + 0x40c))->SetHandle(h);
    PORT_F(char*, e, 0x40c) = e;
    if (own && name) Heap_DeleteArray(name);
}
