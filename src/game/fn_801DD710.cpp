#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void fn_801E5C38(char* g, char* e);
}
// Passes the owner's block and the entry (looked up with stop = 1) to fn_801E5C38.
extern "C" void Mover__Mount(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    fn_801E5C38(g, ts_PopActor(o, ch, 1));
}
