#include "port/types.h"
extern "C" {
extern char CActorSoundEmitter__vtable[];
extern S32 gSound;
int SfxPlayer__StopVoice(int h, void* p);
int Audio__DestroySfxPlayer(int g, int h, int v);
}
// Destructor: restores the table, releases the handle (+4) and frees the object when bit 0 of the flags is set.
extern "C" void CActorSoundEmitter__dtor(char* o, int flags)
{
    PORT_F(char*, o, 0xc) = CActorSoundEmitter__vtable;
    if (PORT_F(S32, o, 8)) SfxPlayer__StopVoice(PORT_F(S32, o, 4), o + 8);
    Audio__DestroySfxPlayer(gSound, PORT_F(S32, o, 4), 1);
    if (flags & 1) delete o;
}
