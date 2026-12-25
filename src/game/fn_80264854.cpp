#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* SoundGroup__CreateVoice(void* l, void* o, void* x);
int fn_8026884C(void* p);
}
struct Pr { char d[0x60]; VS8(a) VS8(b) VS2(c) virtual int Get(int a, int* out); };   // vptr at +0x60, slot 18
// Asks the provider (+0x20) for an entry, resolves it and returns its handle; 0 when none.
extern "C" int SfxPlayer__CreateVoiceForSound(char* o, int a)
{
    int x = 0;
    int t = ((Pr*)PORT_F(char*, o, 0x20))->Get(a, &x);
    if (!t) return 0;
    char* e = SoundGroup__CreateVoice(PORT_F(char*, o, 0x24), o, (void*)t);
    if (!e) return 0;
    return fn_8026884C(e);
}
