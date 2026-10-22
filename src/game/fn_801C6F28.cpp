#include "port/types.h"   // keeps portify off: *(float*)&k reinterprets a LOCAL (host-native), it must stay a plain float*
// Scale callback: v * k (k passed as the context word).
extern "C" float fn_801C6F28(int k, float v)
{
    return v * *(float*)&k;
}
