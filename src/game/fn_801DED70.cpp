#include "port/types.h"
#include "game/vtab.h"
struct Tgt { char d[0xc]; VS8(a) VS1(b) virtual void Run(); };   // slot 9
// Runs slot 9 of the owner's target (+0xa8).
extern "C" void fn_801DED70(char* o)
{
    PORT_F(Tgt*, PORT_F(char*, o, 0xc8), 0xa8)->Run();
}
