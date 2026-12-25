#include "port/types.h"
extern "C" {
extern char gDataPath[];
int LoadContext__LoadActorMotion(void* t, void* p, int a, int b, int c, int d, int e);
}
// Forwards the arguments to the registry with the owner at +0x80.
extern "C" void fn_8023B708(char* o, int a, int b, int c, int d, int e)
{
    LoadContext__LoadActorMotion(gDataPath, PORT_F(char*, o, 0x80), a, b, c, d, e);
}
