#include "port/types.h"
extern "C" {
struct A { char pad[0x6108]; S32 handle; F32 vol; };
extern const F32 lbl_8035FA00[];  // min (and start volume)
extern const F32 lbl_8035FA04[];  // step
extern const F32 lbl_8035FA08[];  // max
extern char lbl_8035F9F4[];
void fn_801C0BD0(const char* name, A* owner, S32* handle, float vol, float start);
void fn_801C0D58(int handle, float vol);
void fn_801C0E70(S32* handle);
void fn_80111B88(A* self, int on) {
    if (on) {
        int h = self->handle;
        if (h == 0) {
            fn_801C0BD0(lbl_8035F9F4, self, &self->handle, self->vol, lbl_8035FA00[0]);
        } else {
            float v = self->vol + lbl_8035FA04[0];
            float nv;
            if (!(v >= lbl_8035FA08[0])) nv = v;
            else nv = lbl_8035FA08[0];
            self->vol = nv;
            fn_801C0D58(h, nv);
        }
    } else {
        int h = self->handle;
        if (h == 0) return;
        float v = self->vol - lbl_8035FA04[0];
        float lo = lbl_8035FA00[0];
        float nv;
        if (!(v <= lo)) nv = v;
        else nv = lo;
        self->vol = nv;
        fn_801C0D58(h, nv);
        if (self->vol > lo) return;
        fn_801C0E70(&self->handle);
        self->handle = on;
    }
}
}
