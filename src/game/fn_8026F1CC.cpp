// ppcdiff: vfill=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.75 PPC_RETF=fn_8026BB1C=2.0,fn_8030BE18=3.0 PPC_RET=fn_8026BB24=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.75 PPC_RETF=fn_8026BB1C=2.0,fn_8030BE18=3.0 PPC_RET=fn_8026BB24=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.75 PPC_RETF=fn_8026BB1C=2.0,fn_8030BE18=0.0
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
struct Curve {
    char pad[0x14];
    VS1(a) virtual Vec3f S1(float);
};
extern "C" {
float fn_8026BB1C(Curve*);
int fn_8026BB24(Curve*);
float fn_8030BE18(float);
void fn_801BDA74(Vec3f*, Vec3f*, int);
}
extern "C" void fn_8026F1CC(Curve* w, float step)
{
    int n = (int)fn_8030BE18(fn_8026BB1C(w) / step);
    for (int i = 0; i < n; i++) {
        Vec3f a = w->S1((float)i * step);
        float t = (float)(i + 1) * step;
        Vec3f b = w->S1(t);
        if (t > fn_8026BB1C(w)) {
            if (fn_8026BB24(w)) b = w->S1(0.0f);
            else b = w->S1(fn_8026BB1C(w));
        }
        fn_801BDA74(&a, &b, 5);
    }
}
