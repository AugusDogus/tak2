// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float fn_80264844(int);
typedef struct VoiceObj { S32 owner; char pad[0x28]; F32 gainA; char pad2[4]; F32 gainB; } VoiceObj;

float Voice__ComputeVolume(VoiceObj *self) {
    float v = fn_80264844(self->owner) * self->gainA * self->gainB;
    float lo = 0.0f;
    float hi = 1.0f;
    float r;
    if (!(v >= lo)) r = lo; else if (!(v <= hi)) r = hi; else r = v;
    return r;
}
}
