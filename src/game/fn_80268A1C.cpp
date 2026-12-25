#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float SoundDef__RandomVolume(void* p);
float SoundDef__RandomPitch(void* p);
}
// Reloads the two values (+0x2c, +0x30) from the object at +4.
extern "C" void fn_80268A1C(char* o)
{
    PORT_F(F32, o, 0x2c) = SoundDef__RandomVolume(PORT_F(char*, o, 4));
    PORT_F(F32, o, 0x30) = SoundDef__RandomPitch(PORT_F(char*, o, 4));
}
