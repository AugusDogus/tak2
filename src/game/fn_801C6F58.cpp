#include "port/types.h"   // portified here; *(int*)&local / *(float*)&local stay plain (host-native reinterpretation of a local)
extern "C" const float lbl_8037AEEC[];   // 1.0
// Scale callback: 1 / (v * k) (k passed as the context word).
extern "C" float fn_801C6F58(int k, float v)
{
    return lbl_8037AEEC[0] / (v * *(float*)&k);
}
