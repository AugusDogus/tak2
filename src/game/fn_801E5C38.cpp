#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80405708;
void fn_80250BD4(void* o, void* c);
}
struct Ob { VS5(a) virtual char* Get(); };   // slot 5
// Attaches the child object; caches its two sub-objects (+0x28 / +0x378) and merges the global flag into the second.
extern "C" void fn_801E5C38(char* o, char* c)
{
    PORT_F(char*, o, 0x57c) = c;
    PORT_F(char*, c, 0x578) = o;
    fn_80250BD4(o, PORT_F(char*, o, 0x57c));
    Ob* r = PORT_F(Ob*, PORT_F(char*, o, 0x57c), 0x98);
    PORT_F(Ob*, o, 0x374) = r;
    if (r) {
        PORT_F(char*, o, 0x28) = r->Get();
        char* s = PORT_F(Ob*, o, 0x374)->Get();
        int g = lbl_80405708;
        PORT_F(char*, o, 0x378) = s;
        if (g) PORT_F(S32, s, 0x10c) |= g;
    } else {
        PORT_F(Ob*, o, 0x28) = r;
        PORT_F(Ob*, o, 0x378) = r;
    }
}
