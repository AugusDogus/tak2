#include "port/types.h"
extern "C" { void fn_801B1EE8(void*, float, F32*, F32*); extern F32 lbl_80406F68; extern F32 lbl_80406F6C; }
extern "C" void fn_801B1F34(void* self, float x, F32* s, F32* c) {
    float a = x;
    if (a > 20.0f || a < -20.0f) a = 0.0f;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    while (a <= -lbl_80406F6C) a += lbl_80406F6C;
    float t;
    float u;
    if (a < -2.3561899662017822f) {
        fn_801B1EE8(self, a + lbl_80406F6C, &t, &u);
        *s = -t; *c = -u;
    } else if (a < -0.785398006439209f) {
        fn_801B1EE8(self, a + 1.570796012878418f, &t, &u);
        *s = -u; *c = t;
    } else if (a <= 0.785398006439209f) {
        fn_801B1EE8(self, a, s, c);
    } else if (a < 2.3561899662017822f) {
        fn_801B1EE8(self, a - 1.570796012878418f, &t, &u);
        *s = u; *c = -t;
    } else {
        fn_801B1EE8(self, a - lbl_80406F6C, &t, &u);
        *s = -t; *c = -u;
    }
}
