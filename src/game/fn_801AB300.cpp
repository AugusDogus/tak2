// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a4=0
// ppcdiff-run: PPC_ARGS=a4=1
// ppcdiff-run: PPC_ARGS=a4=2
#include "port/types.h"
extern "C" {
float fn_8018C46C(float);                 // exp
float fn_8018C860(float, float);          // pow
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
            case 2: v = (fn_8018C46C(t) - 0.5f) / fn_8018C46C(1.0f) * k; break;
            case 3: v = __builtin_fabsf(fn_8018C860(t, k)); break;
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
