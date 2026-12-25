#include "port/types.h"
extern "C" {
extern char gDataPath[];

char* ts_PopString(void* o, int ch, S32* own);
char* NamedPoint__FindByName(char* reg, const char* name, int kind);
void ts_PushFloat(void* o, int ch, float v);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Pushes the three floats of the registry object named by the name argument (-1, -1, -1 when absent).
extern "C" void GetNamedPoint(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* p = NamedPoint__FindByName(gDataPath, name, 0);
    if (p) {
        ts_PushFloat(o, ch, PORT_F(F32, p, 0));
        ts_PushFloat(o, ch, PORT_F(F32, p, 4));
        ts_PushFloat(o, ch, PORT_F(F32, p, 8));
    } else {
        ts_PushInt(o, ch, -1);
        ts_PushInt(o, ch, -1);
        ts_PushInt(o, ch, -1);
    }
    if (own && name) Heap_DeleteArray(name);
}
