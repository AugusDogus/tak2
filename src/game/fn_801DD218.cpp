#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void fn_801F68EC(char* g, char* e, float f);
}
// Passes the owner's block, the entry and the channel float to fn_801F68EC.
extern "C" void Mover__FleeActor_InsidePaths(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    float f = ts_PopFloat(o, ch);
    fn_801F68EC(PORT_F(char*, o, 0xc8), e, f);
}
