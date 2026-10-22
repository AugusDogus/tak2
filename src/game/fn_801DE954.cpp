#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB73C(void* o, int ch, int* own);
float fn_802AB6B8(void* o, int ch);
void fn_801BBA44(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
struct Tgt { char d[0xc]; VS3(a) virtual void SelectAt(int v, float* p); };   // slot 3
// Selects the name argument (as an id; -1 means none) with a channel vector on the owner's target (+0xa8).
extern "C" void fn_801DE954(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = fn_802AB73C(o, ch, &own);
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    V3 v;
    V3* pv = &v;
    v.x = a;
    pv->y = b;
    pv->z = c;
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->SelectAt(id, &v.x);
    if (own && id) fn_801BBA44((void*)id);
}
