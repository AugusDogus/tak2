#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
int ts_PopInt(void* o, int ch);
}
// Sets the entry's flag (+0x504) from the channel value (!= 0).
extern "C" void Mover__NoCliffFalls(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    int v = ts_PopInt(o, ch) != 0;
    PORT_F(S32, e, 0x504) = v;
}
