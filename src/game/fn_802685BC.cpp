#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80262554(void* o, int v);
void SoundChannel__Release(void* p, void* n);
}
// Releases the member (+8) and marks the object finished (+0x20 = 3).
extern "C" void Voice__StopChannel(char* o)
{
    if (PORT_F(S32, o, 8)) {
        fn_80262554(PORT_F(char*, o, 8), 1);
        char* q = PORT_F(char*, o, 8);
        SoundChannel__Release(PORT_F(char*, q, 0x14), q);
        PORT_F(S32, o, 8) = 0;
    }
    PORT_F(S32, o, 0x20) = 3;
}
