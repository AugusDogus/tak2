#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopString(void* o, int ch, S32* own);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Tgt { char d[0xc]; VS7(a) virtual int Query(int id); };   // slot 7
// Sets the channel to the result of slot 7 of the owner's target (+0xa8) for the name argument (as an id; 0 when -1).
extern "C" void Sfx__IsPlaying(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int id = ts_PopString(o, ch, &own);
    int r = 0;
    if (id != -1) r = PORT_F(Tgt*, g, 0xa8)->Query(id);
    ts_PushInt(o, ch, r);
    if (own && id) Heap_DeleteArray((void*)id);
}
