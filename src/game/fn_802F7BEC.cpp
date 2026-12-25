#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct V3 { F32 x, y, z; };
struct Col {
    U8 r, g, b, a;
    Col(const V3& v) { *(U32*)this = 0; r = (int)v.x; g = (int)v.y; b = (int)v.z; }
};
struct Src { S32 a, b; char pad[0x20]; };
struct Light { char pad[0x34]; };
struct O {
    V3 fog; F32 fc; F32 f10; F32 f14; F32 f18; F32 f1c; V3 c20; V3 amb; F32 f38; char p3c[0xc];
    Src src[5];
    Light light[5];
    S32 handle[5];
};
extern "C" {
void fn_8029D518(float, float, float, float);
void fn_802B3F14(float);
void fn_802B3F20(float);
void fn_802B3F84(Col);
void fn_802B3F50(int);
void fn_802B3F38(float);
void fn_802B3F44(float);
void fn_802B3F5C(Col);
void fn_802B3F6C(int);
void fn_802B3F78(float);
void fn_8028AB9C(void*);
void fn_802F8064(O*, Src*, Light*);
void fn_8028B01C(int);
int fn_8028AD28(Light*);
}
extern "C" void fn_802F7BEC(O* o, int doList)
{
    if (!(o->f1c >= o->f18)) o->f1c = o->f18;
    float a = o->f10;
    float n = a * o->f1c;
    float f = a * o->f18;
    float lo = a;
    if (!(n > lo)) lo = n + 100.0f;
    V3& c = o->amb;
    fn_8029D518(c.x * (1.0f / 255.0f), c.y * (1.0f / 255.0f), c.z * (1.0f / 255.0f), o->f38 * (1.0f / 255.0f));
    fn_802B3F14(o->fc);
    fn_802B3F20(lo);
    Col c1(o->fog);
    fn_802B3F84(c1);
    fn_802B3F50(1);
    fn_802B3F38(f);
    fn_802B3F44(n);
    Col c2(o->c20);
    fn_802B3F5C(c2);
    fn_802B3F6C(0);
    fn_802B3F78(o->f14);
    if (doList) {
        fn_8028AB9C(o->p3c);
        int j = 0;
        for (int i = 0; i < 5; i++) {
            if (j <= 4 && o->src[i].b == 1) {
                fn_802F8064(o, &o->src[i], &o->light[j]);
                if (o->handle[j]) fn_8028B01C(o->handle[j]);
                o->handle[j] = fn_8028AD28(&o->light[j]);
                j++;
            }
        }
    }
}
