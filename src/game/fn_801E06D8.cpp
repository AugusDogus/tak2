#include "port/types.h"
extern "C" {
extern char gDataPath[];
extern const char lbl_8037C924[];
int ts_PopInt(void* o, int ch);
int sprintf(char* d, const char* fmt, ...);   // sprintf
char* ts_PopString(void* o, int ch, S32* own);
char* NamedPoint__FindByName(char* reg, const char* name, int kind);
void ts_PushFloat(void* o, int ch, float v);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// As GetNamedPoint for the object named "<name><n>" (n = a channel integer).
extern "C" void GetNamedAndNumberedPoint(char* o, int ch)
{
    int own;
    char buf[0x80];
    char* name = ts_PopString(o, ch, &own);
    int n = ts_PopInt(o, ch);
    sprintf(buf, lbl_8037C924, name, n);
    char* p = NamedPoint__FindByName(gDataPath, buf, 0);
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
