#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_80405F88[4];   // the random generator object
char* fn_802AB73C(void* o, int ch, S32* own);
float fn_801CDFCC(void* rng, float lo, float hi);
void fn_8028D774(char* name, Vec3f* pos, Vec3f* dir, int a, int b, int c, float f1, float f2, float f3, float f4, int e, int f, int g, int h);
void fn_801BBA44(void* p);   // operator delete[]
}
struct Inst { char p0[0x60]; Vec3f lo; Vec3f hi; };
struct Block { char p0[0x80]; GP(Inst) inst; };
struct Owner { char p0[0xc8]; GP(Block) block; };
// Spawns the effect named by the channel argument at a random point inside the owner's bounding box (+0x80 block: min at +0x60, max at +0x6c).
extern "C" void fn_801D7468(Owner* o, int ch)
{
    S32 own;
    char* name = fn_802AB73C(o, ch, &own);
    Block* b = o->block;
    Vec3f pos = (b->inst->hi + b->inst->lo) * 0.5f;
    Vec3f half = (b->inst->hi - b->inst->lo) * 0.25f;
    Vec3f& p = pos;
    float x = fn_801CDFCC(lbl_80405F88, -half.x, half.x);
    float y = fn_801CDFCC(lbl_80405F88, -half.y, half.y);
    float z = fn_801CDFCC(lbl_80405F88, -half.z, half.z);
    p += Vec3f(x, y, z);
    fn_8028D774(name, &p, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) fn_801BBA44(name);
}
