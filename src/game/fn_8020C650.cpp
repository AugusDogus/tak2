// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

// Tests whether v lies in the (possibly wrapped) range [lo, hi].
extern "C" int fn_8020C650(float v, float lo, float hi) {
    int r = 0;
    if ((v <= lo && v >= hi) || (!(v < lo) && !(v > hi))) r = 1;
    return r;
}
