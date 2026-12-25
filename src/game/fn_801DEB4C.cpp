#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopString(void* o, int ch, S32* own);
float ts_PopFloat(void* o, int ch);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS5(a) virtual void SetF(int id, float f); };   // slot 5
// Passes the name argument (as an id) and the channel float to slot 5 of the owner's target (+0xa8).
extern "C" void Sfx__ChangeVolume(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = ts_PopString(o, ch, &own);
    float f = ts_PopFloat(o, ch);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->SetF(id, f);
    if (own && id) Heap_DeleteArray((void*)id);
}
