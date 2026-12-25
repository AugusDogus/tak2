#include "port/types.h"
extern "C" {
extern F32 lbl_8037F064[], lbl_8037F068[];
void fn_801C99B4(void* a, void* b, void* c, void* d, float t, int e, int f);
}
// Finds the first key above the scaled time (+0xc * f) and interpolates the segment ending there.
struct Obj1 { char pad0[0x8]; GP(F32) f8; };
static inline int Inline1(int a, const int& b) { return a * b; }
static inline int Inline2(int a, const int& b) { return a * b; }
extern "C" void fn_802159F8(char* o, int a, int b, float f)
{
    float t = PORT_F(F32, o, 0xc) * f;
    for (int i = 0; i < (*(S32*)(4 + o)); i++) {
        float v = ((Obj1*)o)->f8[i];
        if (v > t) {
            float p = PORT_F(F32 *, o, 8)[i - 1];
            float d = v - p;
            float r;
            if (__builtin_fabsf(d) < 1e-07f) r = lbl_8037F068[0];
            else r = (t - p) / d;
            char* base = PORT_F(char*, o, 0);
            int t1 = 0x24; fn_801C99B4(base + (Inline2(i, 0x24) + t1), base + (i * 0x24 + 0x30), base + 0x3c + (i * t1), base + 0x48 + (i * t1), r, a, b);
            break;
        }
    }
}
