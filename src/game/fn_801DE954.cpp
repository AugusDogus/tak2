#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopString(void* o, int ch, int* own);
float ts_PopFloat(void* o, int ch);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
struct Tgt { char d[0xc]; VS3(a) virtual void SelectAt(int v, float* p); };   // slot 3
// Selects the name argument (as an id; -1 means none) with a channel vector on the owner's target (+0xa8).
extern "C" void Sfx__PlayAtPos(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = ts_PopString(o, ch, &own);
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    V3 v;
    V3* pv = &v;
    v.x = a;
    pv->y = b;
    pv->z = c;
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->SelectAt(id, &v.x);
    if (own && id) Heap_DeleteArray((void*)id);
}
