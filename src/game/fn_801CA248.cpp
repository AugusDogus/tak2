#include "port/types.h"
extern "C" {
extern S32 gSound;
int AvatarVoice__Stop(void* o);
void StreamQueue__Kill(char* g);
}
// Command handler: kind 2 first stops the global effect when it is running, then releases the object.
extern "C" int AvatarVoice__Cancel(char* o, int kind)
{
    if (kind == 2) {
        char* g = (char*)gSound + 0xcc;
        bool run = PORT_F(S32, g, 0x80) != 0;
        if (run) StreamQueue__Kill(g);
    }
    return AvatarVoice__Stop(o);
}
