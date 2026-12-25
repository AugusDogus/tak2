#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_8018E650(char* d, const char* fmt, ...);   // sprintf
Vec3f* fn_801CC020(void* reg, const char* name, int kind);
void fn_802AB5A4(void* o, int ch, float v);
void fn_801BBA44(void* p);   // operator delete[]
}
extern char lbl_803D53E4[];
struct Block { char p0[0x34]; Vec3f pos; };
struct Owner { char p0[0xc8]; GP(Block) block; };
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
inline Vec3f& Self(Vec3f& v) { return v; }
// Finds among the numbered points "<name>1", "<name>2", ... the one nearest to the owner's position and pushes its position (-1, -1, -1 when there is none).
extern "C" void fn_801D8480(Owner* o, int ch)
{
    S32 own;
    char* name = fn_802AB73C(o, ch, &own);
    Vec3f best(-1.0f, -1.0f, -1.0f);
    float bestDist = 2e32f;
    const Vec3f& me = o->block->pos;
    int i = 0;
    char buf[0x100];
    Vec3f* p;
    for (; fn_8018E650(buf, "%s%d", name, i + 1), (p = fn_801CC020(lbl_803D53E4, buf, 0)) != 0; i++) {
        float d = LenSq(*p - me);
        if (!(d >= bestDist)) {
            bestDist = d;
            best = *p;
        }
    }
    fn_802AB5A4(o, ch, best.x);
    fn_802AB5A4(o, ch, Self(best).y);
    fn_802AB5A4(o, ch, Self(best).z);
    if (own && name) fn_801BBA44(name);
}
