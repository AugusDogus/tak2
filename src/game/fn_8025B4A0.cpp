#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_8025B694(void* o, int a);
void fn_8026012C(void* p);
void fn_8025DBEC(void* o);
void fn_8026A4F0(void);
}
struct Ob { char d[0x60]; VS2(a) virtual void Free(); };   // vptr at +0x60, slot 2
// Shuts the object down: base teardown, member, and releases the child (+0x180).
extern "C" void Audio__Shutdown(char* o)
{
    fn_8025B694(o, 0);
    fn_8026012C(o + 0xcc);
    fn_8025DBEC(o);
    fn_8026A4F0();
    Ob* c = PORT_F(Ob*, o, 0x180);
    if (c) c->Free();
    PORT_F(S32, o, 0x180) = 0;
}
