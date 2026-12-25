#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_80405F88[4];   // the random generator object
char* ts_PopString(void* o, int ch, S32* own);
float RandRange(void* rng, float lo, float hi);
int ParticleEffect_Spawn(char* name, Vec3f* pos, Vec3f* dir, int a, int b, float f1, float f2, int c, float f3, float f4, int e, int f, int g, int h);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Inst { char p0[0x60]; Vec3f lo; Vec3f hi; };
struct Block { char p0[0x80]; GP(Inst) inst; };
struct Owner { char p0[0xc8]; GP(Block) block; };
// Spawns the effect named by the channel argument at a random point inside the owner's bounding box (+0x80 block: min at +0x60, max at +0x6c).
extern "C" void Actor__RandomParticleEffect(Owner* o, int ch)
{
    S32 own;
    char* name = ts_PopString(o, ch, &own);
    Block* b = o->block;
    Vec3f pos = (b->inst->hi + b->inst->lo) * 0.5f;
    Vec3f half = (b->inst->hi - b->inst->lo) * 0.25f;
    Vec3f& p = pos;
    float x = RandRange(lbl_80405F88, -half.x, half.x);
    float y = RandRange(lbl_80405F88, -half.y, half.y);
    float z = RandRange(lbl_80405F88, -half.z, half.z);
    p += Vec3f(x, y, z);
    ParticleEffect_Spawn(name, &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) Heap_DeleteArray(name);
}
