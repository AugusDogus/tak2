#include "port/types.h"
extern "C" {
extern F32 lbl_80406388;
extern F32 lbl_8040638C;
extern F32 lbl_80404870[16];
extern S16 lbl_80404830[32];
}
extern "C" void fn_802F649C(int n, float f) {
    float k = 1.0f / 15.0f;
    float scale = n;
    lbl_80406388 = f;
    lbl_8040638C = 1.0f / (f * k);
    for (int i = 0; i < 16; i++) lbl_80404870[i] = (float)i * k * scale;
    for (int i = 0; i < 32; i++) lbl_80404830[i] = i;
}
