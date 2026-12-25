#include "port/types.h"
#include "game/vtab.h"
extern "C" { int fn_8026410C(void* w, int r, int b); int SfxPlayer__StartVoice(void* w, int r); void fn_80264590(void* w, int r); }
struct W { char d[0x3c]; VS1(f0) virtual int s1(); };
struct O { S32 pad; GP(W) w; };
extern "C" void CActorSoundEmitter__PlaySound(O* o, int u, int b) {
    int r = o->w->s1();
    fn_8026410C(o->w, r, b);
    SfxPlayer__StartVoice(o->w, r);
    fn_80264590(o->w, r);
}
