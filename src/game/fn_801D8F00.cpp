#include "port/types.h"
extern "C" {
extern F32 lbl_8037C94C[];
extern char gDataPath[];
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int Skeleton__FindBoneByName(int tbl, GP(char)* out, char* name);
S32* LoadModelDBL(void* reg, char* name, int a, int b);
int fn_80285C44(int reg, char* g, char* item, float f1, F32* v, float f2);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Creates an object from two names and a float: the first name selects an item, the second a registry entry; the handle goes to the channel.
extern "C" void Protagonist__CreateModelAttacher(char* o, int ch)
{
    int own;
    char* item;
    float a = ts_PopFloat(o, ch);
    char* n1 = ts_PopString(o, ch, &own);
    V3 v;
    V3* pv = &v;
    char* n2 = ts_PopString(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    float k = lbl_8037C94C[0];
    v.x = k;
    pv->y = k;
    pv->z = k;
    Skeleton__FindBoneByName(PORT_F(S32, PORT_F(char*, g, 0x80), 0xc), &item, n1);
    S32* r = LoadModelDBL(gDataPath, n2, 0, 0);
    int h = fn_80285C44(*r, g, item, a, &v.x, k);
    ts_PushInt(o, ch, h);
    if (own) {
        if (n2) Heap_DeleteArray(n2);
        if (n1) Heap_DeleteArray(n1);
    }
}
