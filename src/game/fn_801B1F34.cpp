#include "port/types.h"
extern "C" { void Math__SinCosTaylor(void*, float, F32*, F32*); extern F32 lbl_80406F68; extern F32 lbl_80406F6C; }
extern "C" void fn_801B1F34(void* self, float x, F32* s, F32* c) {
    float a = x;
    if (a > 20.0f || a < -20.0f) a = 0.0f;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    while (a <= -lbl_80406F6C) a += lbl_80406F6C;
    float t;
    float u;
    if (a < -2.3561899662017822f) {
        Math__SinCosTaylor(self, a + lbl_80406F6C, &t, &u);
        *s = -t; *c = -u;
    } else if (a < -0.785398006439209f) {
        Math__SinCosTaylor(self, a + 1.570796012878418f, &t, &u);
        *s = -u; *c = t;
    } else if (a <= 0.785398006439209f) {
        Math__SinCosTaylor(self, a, s, c);
    } else if (a < 2.3561899662017822f) {
        Math__SinCosTaylor(self, a - 1.570796012878418f, &t, &u);
        *s = u; *c = -t;
    } else {
        Math__SinCosTaylor(self, a - lbl_80406F6C, &t, &u);
        *s = -t; *c = -u;
    }
}
