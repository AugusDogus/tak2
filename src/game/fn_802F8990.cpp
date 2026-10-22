#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A6A8[];
extern const F32 lbl_8038A6AC[];
extern int lbl_804060E8, lbl_804060EC;
extern GP(char) lbl_804060E4;
void fn_802C0C7C(void*);
void fn_802C0E3C(void*);
}
static inline int Dbl(unsigned v)
{
    int d = v * 2;
    if (d >= 0xff)
        d = 0xff;
    return d;
}
static inline float Fall(float d, float r, float inv, float one, float zero)
{
    float a = __builtin_fabs(d);
    float f = one;
    if (!(a <= r)) {
        f = one - (a - r) * inv;
        if (f < zero)
            f = zero;
    }
    return f;
}
extern "C" void fn_802F8990(unsigned color, float cx, float cz, float rad, float width)
{
    unsigned char c[4];
    unsigned char t[4];
    c[0] = Dbl(color >> 24);
    c[1] = Dbl((color >> 16) & 0xff);
    c[2] = Dbl((color >> 8) & 0xff);
    c[3] = Dbl(color & 0xff);
    t[0] = c[3];
    t[1] = c[2];
    t[2] = c[1];
    t[3] = c[0];
    float one = lbl_8038A6A8[0];
    float zero = lbl_8038A6AC[0];
    float inv = one / width;
    fn_802C0C7C(lbl_804060E4);
    float fx = zero;
    for (int i = 0; i < lbl_804060E8 + 1;) {
        float fall1 = Fall(fx - cx, rad, inv, one, zero);
        float fz = zero;
        int j;
        int ni = i + 1;
        for (j = 0; j < lbl_804060EC + 1;) {
            float fall2 = Fall(fz - cz, rad, inv, one, zero);
            float s = fall1 * fall2;
            if (s < zero)
                s = zero;
            else if (s > one)
                s = one;
            int ix = j + i * (lbl_804060EC + 1);
            char* V = F(char*, lbl_804060E4, 0);
            U32* px = (U32*)(F(char*, V, 0x2c) + ix * F(int, V, 0x24) + F(int, V, 0x38));
            unsigned w = *px;
            int cur0 = w >> 24;
            int cur1 = (w >> 16) & 0xff;
            int cur2 = (w >> 8) & 0xff;
            int cur3 = w & 0xff;
            int n0 = (int)((float)(t[0] - cur0) * s + (float)cur0);
            int n1 = (int)((float)(t[1] - cur1) * s + (float)cur1);
            int n2 = (int)((float)(t[2] - cur2) * s + (float)cur2);
            int n3 = (int)((float)(t[3] - cur3) * s + (float)cur3);
            w = (w & 0x00ffffff) | ((unsigned)n0 << 24);
            w = (w & 0xff00ffff) | (((unsigned)n1 & 0xff) << 16);
            w = (w & 0xffff00ff) | (((unsigned)n2 & 0xff) << 8);
            w = (w & 0xffffff00) | ((unsigned)n3 & 0xff);
            *px = w;
            j++;
            fz = fz + one / (float)(lbl_804060EC + 1);
        }
        i = ni;
        fx = fx + one / (float)(lbl_804060E8 + 1);
    }
    fn_802C0E3C(lbl_804060E4);
}
