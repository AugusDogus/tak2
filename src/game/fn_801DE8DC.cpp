#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB73C(void* o, int ch, S32* own);
void fn_801BBA44(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS1(a) virtual void Select(int v); };   // slot 1
// Selects the name argument (as an id; -1 means none) on the owner's target (+0xa8).
extern "C" void fn_801DE8DC(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = fn_802AB73C(o, ch, &own);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->Select(id);
    if (own && id) fn_801BBA44((void*)id);
}
