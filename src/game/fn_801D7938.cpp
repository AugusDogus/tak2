#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEmitter_Create(char* name, int f, int e, int d, int c, int b, int a, int z, int w);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates the object named by the channel argument from six integer channel values and stores its handle in the channel.
extern "C" void Actor__ParticleEmitter(char* o, int ch)
{
    int own;
    int a = ts_PopInt(o, ch) != 0;
    int b = ts_PopInt(o, ch);
    int c = ts_PopInt(o, ch) != 0;
    int d = ts_PopInt(o, ch);
    int e = ts_PopInt(o, ch);
    int f = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    int h = ParticleEmitter_Create(name, f, e, d, c, b, a, 0, -1);
    ts_PushInt(o, ch, h);
    if (own && name) Heap_DeleteArray(name);
}
