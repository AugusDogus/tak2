#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopString(void* o, int ch, S32* own);

void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS8(a) virtual void Select3(int id); };   // slot 8
// Passes the name argument (as an id; -1 means none) to slot 8 of the owner's target (+0xa8).
extern "C" void Voice__Play(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = ts_PopString(o, ch, &own);
    if (id != -1) PORT_F(Tgt*, g, 0xa8)->Select3(id);
    if (own && id) Heap_DeleteArray((void*)id);
}
