#include "port/types.h"
#include "game/vtab.h"
// Stores the value in entry i of the table at +8.
extern "C" void fn_802809E4(char* o, int i, int v)
{
    PORT_F(S32*, o, 8)[i] = v;
}
