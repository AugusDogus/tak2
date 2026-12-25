#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* memset(void* p, int c, unsigned n);
int AnimMixer__Create(int b, int a);
}
// Clears the 0x1cc-byte record, links it to itself and creates the resource when given.
extern "C" void Instance__Initialize(char* o, int a, int b)
{
    memset(o, 0, 0x1cc);
    char* t = o + 0xb0;
    PORT_F(char*, o, 0x100) = o;
    PORT_F(char*, o, 0x94) = t;
    if (a) PORT_F(S32, o, 0x174) = AnimMixer__Create(b, a);
}
