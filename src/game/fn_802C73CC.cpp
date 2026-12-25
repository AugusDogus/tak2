// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct UiAnimator {
    F32 f0, f4, f8, f12;
    U8 b16; char p17; U8 b18, b19;
    U32 w20, w24;
    char g28[4];
    U32 w32, w36, w40;
    GP(void) vt44;
} UiAnimator;

typedef void (*RewindFn)(void *, float);

void UiAnimator__Rewind(UiAnimator *self) {
    void *vt = self->vt44;
    short adjust;
    RewindFn fn;

    self->w20 = 0;
    self->w24 = 0;
    adjust = *(S16 *)((char *)vt + 232);
    fn = *(RewindFn *)((char *)vt + 236);
    fn((char *)self + adjust, 0.0f);
}
}
