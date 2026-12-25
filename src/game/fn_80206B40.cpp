// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void fn_802069E0(void*, float, float, float, int);
void fn_80206A54(void*, float, float, float, int);
void fn_80206AC8(void*, float, float, float, int);
}
// Starts the three channel ramps from the vector.
extern "C" void fn_80206B40(void *self, F32 *vec, int dur, float rate0, float rate1) {
    float r0 = rate0;
    int d = dur;
    float r1 = rate1;
    void *s = self;
    fn_802069E0(self, vec[0], r0, r1, d);
    fn_80206A54(s, vec[1], r0, r1, d);
    fn_80206AC8(s, vec[2], r0, r1, d);
}
