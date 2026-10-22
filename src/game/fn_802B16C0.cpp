#include "port/types.h"
struct W { S32 w; };
extern "C" void fn_802B16C0(S32* d, S32* s) {
    for (int i = 0; i < 0x278 / 4; i++) d[i] = s[i];
}
