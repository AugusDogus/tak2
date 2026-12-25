#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
}
// ORs the channel value into the entry's flag word (+0x10c).
extern "C" void Actor__RegisterActorToSendDeathEvent(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    char* p = ts_PopActor(o, ch, 0);
    PORT_F(U32, p, 0x10c) = PORT_F(U32, p, 0x10c) | v;
}
