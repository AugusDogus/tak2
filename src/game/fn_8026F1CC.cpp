#include "game/vtab.h"
#include "math/vec.h"
struct Curve {
    char pad[0x14];
    VS1(a) virtual Vec3f S1(float);
};
extern "C" {
float CPath_GetLength(Curve*);
int fn_8026BB24(Curve*);
float ceilf(float);
void fn_801BDA74(Vec3f*, Vec3f*, int);
}
extern "C" void fn_8026F1CC(Curve* w, float step)
{
    int n = (int)ceilf(CPath_GetLength(w) / step);
    for (int i = 0; i < n; i++) {
        Vec3f a = w->S1((float)i * step);
        float t = (float)(i + 1) * step;
        Vec3f b = w->S1(t);
        if (t > CPath_GetLength(w)) {
            if (fn_8026BB24(w)) b = w->S1(0.0f);
            else b = w->S1(CPath_GetLength(w));
        }
        fn_801BDA74(&a, &b, 5);
    }
}
