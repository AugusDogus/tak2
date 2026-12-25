#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
int TextureAnim__SetFrame(void*, unsigned short);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
struct O {
    GP(O) next; S32 f4;
    S16 t;
    S16 s;
    U16 i;
    U16 fl;
    S32 f10, f14;
    F32 a, b, c;
    F32 da, db, dc;
};
extern "C" void fn_802B724C(O* o, int dt)
{
    if (o->fl & 2) {
        unsigned short i = o->i; if (o->s != -1) {
            o->t -= dt;
            if (o->t <= 0) { do {
                    o->t += o->s;
                    i++;
            }  while (o->t <= 0); }
        }
        TextureAnim__SetFrame(o, i);
        if (o->fl & 1) {
            float f = (float)dt * 0.001f;
            o->a += o->da * f;
            if (o->a > 1.0f) o->a -= 1.0f;
            else if (o->a < 0.0f) o->a += 1.0f;
            o->b += o->db * f;
            if (o->b > 1.0f) o->b -= 1.0f;
            else if (o->b < 0.0f) o->b += 1.0f;
            o->c = WrapPi(o->c + o->dc * f);
        }
    }
}
