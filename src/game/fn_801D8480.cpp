#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int sprintf(char* d, const char* fmt, ...);   // sprintf
Vec3f* NamedPoint__FindByName(void* reg, const char* name, int kind);
void ts_PushFloat(void* o, int ch, float v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
extern char gDataPath[];
struct Block { char p0[0x34]; Vec3f pos; };
struct Owner { char p0[0xc8]; GP(Block) block; };
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
inline Vec3f& Self(Vec3f& v) { return v; }
// Finds among the numbered points "<name>1", "<name>2", ... the one nearest to the owner's position and pushes its position (-1, -1, -1 when there is none).
extern "C" void Actor__GetNearestNamedPoint(Owner* o, int ch)
{
    S32 own;
    char* name = ts_PopString(o, ch, &own);
    Vec3f best(-1.0f, -1.0f, -1.0f);
    float bestDist = 2e32f;
    const Vec3f& me = o->block->pos;
    int i = 0;
    char buf[0x100];
    Vec3f* p;
    for (; sprintf(buf, "%s%d", name, i + 1), (p = NamedPoint__FindByName(gDataPath, buf, 0)) != 0; i++) {
        float d = LenSq(*p - me);
        if (!(d >= bestDist)) {
            bestDist = d;
            best = *p;
        }
    }
    ts_PushFloat(o, ch, best.x);
    ts_PushFloat(o, ch, Self(best).y);
    ts_PushFloat(o, ch, Self(best).z);
    if (own && name) Heap_DeleteArray(name);
}
