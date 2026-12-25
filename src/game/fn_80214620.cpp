#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0xc]; VS2(a) virtual void Activate(); };   // vptr at +0xc, slot 2
extern "C" Ob* CameraList_Find(char* o, int id);
// Finds the entry with the id, makes it current (+0x10) and activates it; returns whether found.
extern "C" int fn_80214620(char* o, int id)
{
    Ob* e = CameraList_Find(o, id);
    int r;
    if (e) {
        PORT_F(Ob*, o, 0x10) = e;
        e->Activate();
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
