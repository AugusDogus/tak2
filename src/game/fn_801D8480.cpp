#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C92C[];   // large initial distance
extern F32 lbl_8037C930[];   // -1.0
extern const char lbl_8037C924[];
extern char lbl_803D53E4[];
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_8018E650(char* d, const char* fmt, ...);   // sprintf
char* fn_801CC020(void* reg, const char* name, int kind);
void fn_802AB5A4(void* o, int ch, float v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Finds among the numbered objects "<name>1", "<name>2", ... the one nearest to the owner's position (+0x34 of its block) and pushes its position (-1, -1, -1 when there is none).
extern "C" void fn_801D8480(char* o, int ch)
{
    int own;
    char buf[0x100];
    char* name = fn_802AB73C(o, ch, &own);
    Vec3f best;
    float bd = lbl_8037C92C[0];
    best.x = lbl_8037C930[0];
    best.z = lbl_8037C930[0];
    best.y = lbl_8037C930[0];
    Vec3f* me = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    int i = 0;
    for (;;) {
        i++;
        fn_8018E650(buf, lbl_8037C924, name, i);
        char* p = fn_801CC020(lbl_803D53E4, buf, 0);
        if (!p) break;
        Vec3f* pp = (Vec3f*)p;
        Vec3f d = *pp - *me;
        float s = (d * d).Ref().Sum();
        if (s >= bd) continue;
        bd = s;
        best = *pp;
    }
    fn_802AB5A4(o, ch, best.x);
    fn_802AB5A4(o, ch, best.y);
    fn_802AB5A4(o, ch, best.z);
    if (own && name) fn_801BBA44(name);
}
