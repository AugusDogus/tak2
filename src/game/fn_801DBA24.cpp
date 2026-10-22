#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
int fn_8026C034(char* e);
int fn_8026C3A4(int a, char* name, int b);
void fn_801BBA44(void* p);   // operator delete[]
}
struct Sub { char d[0xa0]; VS8(a) VS3(b) virtual void SetHandle(int h); };   // slot 11
// Looks up the name argument and hands the result to the entry's sub-object (+0x40c), then links the sub-object back to the entry.
extern "C" void fn_801DBA24(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    int h = fn_8026C3A4(fn_8026C034(e), name, -1);
    ((Sub*)(e + 0x40c))->SetHandle(h);
    PORT_F(char*, e, 0x40c) = e;
    if (own && name) fn_801BBA44(name);
}
