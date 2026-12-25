#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_8026884C(void* n);
void fn_8026A624(void* p);
}
struct Ob { char d[0x64]; VS2(a) virtual void Removed(char* n); };   // vptr at +0x64, slot 2
// Unlinks the node from the list at +0x48 (head/tail/count; linked by +0x4c prev, +0x50 next), releases its resource and notifies.
extern "C" void SoundGroup__ReleaseVoice(char* o, char* n)
{
    if (n) {
        char* r = fn_8026884C(n);
        if (r) fn_8026A624(r);
        char* l = o + 0x48;
        if (PORT_F(char*, o, 0x48) == n) PORT_F(S32, o, 0x48) = PORT_F(S32, n, 0x50);
        else PORT_F(S32, PORT_F(char*, n, 0x4c), 0x50) = PORT_F(S32, n, 0x50);
        if (PORT_F(char*, l, 4) == n) PORT_F(S32, l, 4) = PORT_F(S32, n, 0x4c);
        else PORT_F(S32, PORT_F(char*, n, 0x50), 0x4c) = PORT_F(S32, n, 0x4c);
        int z = 0;
        PORT_F(S32, n, 0x4c) = z;
        PORT_F(S32, n, 0x50) = z;
        PORT_F(S32, l, 0xc) = PORT_F(S32, l, 0xc) - 1;
        ((Ob*)o)->Removed(n);
    }
}
