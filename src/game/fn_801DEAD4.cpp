#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB73C(void* o, int ch, S32* own);

void fn_801BBA44(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS4(a) virtual void Select2(int id); };   // slot 4
// Passes the name argument (as an id; -1 means none) to slot 4 of the owner's target (+0xa8).
extern "C" void fn_801DEAD4(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = fn_802AB73C(o, ch, &own);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->Select2(id);
    if (own && id) fn_801BBA44((void*)id);
}
