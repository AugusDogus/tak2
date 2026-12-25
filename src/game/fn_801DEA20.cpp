#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopString(void* o, int ch, S32* own);

void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS2(a) virtual void Pair(int id, int id2); };   // slot 2
// Passes two names (as ids; -1 means none for the first) to slot 2 of the owner's target (+0xa8).
extern "C" void Sfx__PlayAtBone(char* o, int ch)
{
    int own1;
    int own2;
    char* g = PORT_F(char*, o, 0xc8);
    int id = ts_PopString(o, ch, &own1);
    int id2 = ts_PopString(o, ch, &own2);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->Pair(id, id2);
    if (own1 && id) Heap_DeleteArray((void*)id);
    if (own2 && id2) Heap_DeleteArray((void*)id2);
}
