#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEmitter_Create(char* name, char* pos, char* dir, int a, int b, int c, int d, int e, int f);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates the object named by the channel argument at the owner's position (+0x34) with its direction (+0x64) and stores its handle in the channel.
extern "C" void Actor__ParticleEmitterMov(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* blk = PORT_F(char*, o, 0xc8);
    int h = ParticleEmitter_Create(name, blk + 0x34, blk + 0x64, 0, 0, 0, 0, 0, -1);
    ts_PushInt(o, ch, h);
    if (own && name) Heap_DeleteArray(name);
}
