#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int CActor_GetBoneMatrix(char* g, char* name, unsigned char* out);
int fn_802A0CE8(char* g, int b, S32* i2, float f1, float f2, float f3, float f4, float f5, float f6, int flag);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates a timed object from eight channel values (six floats, a flag and an integer) for the named entry of the owner's block and stores the handle in the channel.
extern "C" void Actor__CreateSwoosh(char* o, int ch)
{
    int own;
    unsigned char b;
    int flag = 1;
    float a = ts_PopFloat(o, ch);
    float bb = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    float d = ts_PopFloat(o, ch);
    if (ts_PopInt(o, ch) == 0) flag = 0;
    float e = ts_PopFloat(o, ch);
    float f = ts_PopFloat(o, ch);
    int i2 = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    CActor_GetBoneMatrix(g, name, &b);
    int h = fn_802A0CE8(g, b, &i2, f, e, d, c, bb, a, flag);
    ts_PushInt(o, ch, h);
    if (own && name) Heap_DeleteArray(name);
}
