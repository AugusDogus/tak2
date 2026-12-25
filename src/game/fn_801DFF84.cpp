#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
int CActor_StartAnimation(char* e, int v, int a, int b, int c);
}
// Calls CActor_StartAnimation on the entry (stop = 1) with the channel value (16 bits) and flag 1.
extern "C" void StartEnvActorAnimation(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    char* e = ts_PopActor(o, ch, 1);
    if (e) CActor_StartAnimation(e, v & 0xffff, 1, 0, 0);
}
