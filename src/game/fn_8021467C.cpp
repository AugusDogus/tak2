#include "port/types.h"
#include "game/vtab.h"
struct Ob { char p0[4]; GP(Ob) next; char p8[4]; VS4(a) virtual int Id(); };
struct Owner { char p0[0x10]; GP(Ob) head; };
// Walks the circular list starting at +0x10 and returns the entry with the id (0 when none).
extern "C" Ob* CameraList_Find(Owner* o, int id)
{
    Ob* h = o->head;
    if (!h) return 0;
    Ob* e = h;
    do {
        if (e->Id() == id) return e;
        e = e->next;
    } while (e != o->head && e);
    return 0;
}
