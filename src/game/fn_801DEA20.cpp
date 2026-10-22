#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB73C(void* o, int ch, S32* own);

void fn_801BBA44(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS2(a) virtual void Pair(int id, int id2); };   // slot 2
// Passes two names (as ids; -1 means none for the first) to slot 2 of the owner's target (+0xa8).
extern "C" void fn_801DEA20(char* o, int ch)
{
    int own1;
    int own2;
    char* g = PORT_F(char*, o, 0xc8);
    int id = fn_802AB73C(o, ch, &own1);
    int id2 = fn_802AB73C(o, ch, &own2);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->Pair(id, id2);
    if (own1 && id) fn_801BBA44((void*)id);
    if (own2 && id2) fn_801BBA44((void*)id2);
}
