#include "port/types.h"
struct M9 { F32 f[9]; M9& operator=(const M9& o){ f[0]=o.f[0]; f[1]=o.f[1]; f[2]=o.f[2]; f[3]=o.f[3]; f[4]=o.f[4]; f[5]=o.f[5]; f[6]=o.f[6]; f[7]=o.f[7]; f[8]=o.f[8]; return *this; } };
struct V3 { S32 a, b, c; };
struct O;
extern "C" void* fn_80269408(void*, O*);
extern "C" void* SoundGroup__NextVoiceForPlayer(void*, O*, void*);
extern "C" void fn_80267940(void*);
extern "C" int Sfx2DPlayer__Activate(O*);
struct O {
    char pad[0x24];
    GP(void) p24;
    char pad2[0x6c - 0x28];
    S32 m6c;
    M9 m70;
    GP(M9) s94;
    V3 v98;
    GP(V3) sa4;
    S32 a8;
};
extern "C" int Sfx3DPlayer__Activate(O* o) {
    void* e = fn_80269408(o->p24, o);
    if (e) {
        do {
            fn_80267940(e);
            e = SoundGroup__NextVoiceForPlayer(o->p24, o, e);
        } while (e);
    }
    o->a8 = 0;
    if (o->m6c == 1) {
        o->m6c = 2;
        o->m70 = *o->s94;
        o->v98 = *o->sa4;
    }
    return Sfx2DPlayer__Activate(o);
}
