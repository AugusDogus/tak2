#include "port/types.h"
extern "C" {
float expf(float);                 // exp
float powf(float, float);          // pow
}
// Fills an n entry table with an odd response curve: `lead` percent of each half is 0, the last `tail` percent is 1.
extern "C" int fn_801AB300(void* self, F32* out, int n, int mode, float k, float lead, float tail)
{
    int h = (unsigned)n >> 1;
    float t = 0.0f;
    int lo = (unsigned)((float)h * lead * 0.01f);
    int hi = h - (unsigned)((float)h * tail * 0.01f);
    float step = 1.0f / (((float)h - 1.0f) * (100.0f - lead - tail) * 0.01f);
    if (k == 0.0f) k = 1.0f;
    for (int i = 0; i < h + 1; i++) {
        float v;
        if (i <= lo) {
            v = 0.0f;
        } else if (i >= hi && tail != 0.0f) {
            v = 1.0f;
        } else {
            switch (mode) {
            case 0: v = t * k; break;
            case 1: v = t * t * k; break;
            case 2: v = (expf(t) - 0.5f) / expf(1.0f) * k; break;
            case 3: v = __builtin_fabsf(powf(t, k)); break;
            }
            t += step;
        }
        if (v > 1.0f) v = 1.0f;
        else if (v < 0.0f) v = 0.0f;
        if (h - i >= 0) out[h - i] = -v;
        if (h + i < n) out[h + i] = v;
    }
    return 1;
}
