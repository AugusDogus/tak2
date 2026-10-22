#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0xc]; VS4(a) virtual int Id(); };   // vptr at +0xc, slot 4; next at +4
// Walks the circular list starting at +0x10 and returns the entry with the id (0 when none).
extern "C" Ob* fn_8021467C(char* o, int id)
{
    Ob* h = PORT_F(Ob*, o, 0x10);
    if (h) {
        Ob* e = h;
        do {
            if (e->Id() == id) return e;
            e = PORT_F(Ob*, e, 4);
            if (e == PORT_F(Ob*, o, 0x10)) break;
        } while (e);
    }
    return 0;
}
