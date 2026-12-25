#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8020CAE0(int a);
struct Sub { S32 d0; VS4(f0) virtual int s4(); };
struct O { char pad[0x2c]; Sub sub; char pad2[0x54 - 0x2c - 8]; S32 c54, c58; U32 c5c; };
extern "C" int EnvSoundSource__CheckTriggerTime(O* o, unsigned a) {
    if (!((Sub*)((char*)o + 0x2c))->s4()) return 0;
    int f = 0;
    if (o->c54) { if (o->c58) f = 1; }
    unsigned v = o->c5c;
    if (f) {
        int w = o->c58;
        if (a > v + w * 2) {
            o->c5c = a + fn_8020CAE0(w);
            return 0;
        }
    }
    return a >= v;
}
