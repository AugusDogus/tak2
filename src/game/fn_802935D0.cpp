// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_8029370C(unsigned int);
void Emitter__ResetEmissionState(char*);
extern GP(char) gParticleEmitters[];

int Emitter__Activate(unsigned int id) {
    int off = (id >> 16) * 0x110;
    int cur = PORT_F(S32, gParticleEmitters[0] + off, 0);
    char* e = gParticleEmitters[0] + off;
    if (cur != (int)id) {
        return 0;
    }
    if (fn_8029370C(cur) != 0) {
        return 0;
    }
    PORT_F(S32, e, 4) = PORT_F(S32, e, 4) | 0x40;
    Emitter__ResetEmissionState(e);
    return 1;
}
}
