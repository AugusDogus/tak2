#include "port/types.h"
extern "C" float fn_8018CF54(float);
extern "C" int fn_801B6330(float b, float c, F32* out1, F32* out2, int complex) {
    if (!(__builtin_fabsf(c) >= 1.000000013351432e-10f)) {
        *out1 = b;
        *out2 = 0.0f;
        return 1;
    }
    float disc = b * b + c * 4.0f;
    if (!(disc >= 0.0f)) {
        if (complex) {
            *out1 = b * 0.5f;
            *out2 = fn_8018CF54(-disc) * 0.5f;
        }
        return 0;
    }
    *out2 = fn_8018CF54(disc);
    *out1 = (b + *out2) * 0.5f;
    *out2 = (b - *out2) * 0.5f;
    return 1;
}
