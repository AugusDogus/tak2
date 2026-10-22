#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB73C(void* o, int ch, S32* own);
float fn_802AB6B8(void* o, int ch);
void fn_801BBA44(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS5(a) virtual void SetF(int id, float f); };   // slot 5
// Passes the name argument (as an id) and the channel float to slot 5 of the owner's target (+0xa8).
extern "C" void fn_801DEB4C(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = fn_802AB73C(o, ch, &own);
    float f = fn_802AB6B8(o, ch);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->SetF(id, f);
    if (own && id) fn_801BBA44((void*)id);
}
