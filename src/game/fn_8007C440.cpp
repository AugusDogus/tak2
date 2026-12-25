#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId lbl_803C5D5C[];
int fn_800862D4(char*, int);
GP(char)* fn_80086358(char*, int);
void fn_80080810(char*, Mtx33*, Vec3f*, Vec3f*, Vec3f*, S32*, GP(char)*, int, int);
}
struct Mat3 : Mtx33 {
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Player hit by a thrower: take item 0x3e from the player's inventory and launch it from `from`
// toward this object's owner (speed 25, aimed 0.6 above its origin).
extern "C" void fn_8007C440(char* o, Vec3f* from, void* b, S32* tgt)
{
    Vec3f pos = F(Vec3f, o, 0x34);
    Mat3 m;
    Vec3f dir;
    Vec3f spin;
    if ((*tgt & lbl_803C5D5C[0].mask) != lbl_803C5D5C[0].val) return;
    char* inv = (char*)tgt + 0x5c4c;
    fn_800862D4(inv, 0x3e);
    GP(char)* item = fn_80086358(inv, 0x3e);
    char* obj = item[0];
    Vec3f aim = F(Vec3f, F(char*, o, 0x374), 0x34);
    aim.y += 0.6f;
    dir = aim - *from;
    NormFast(dir);
    dir = dir * 25.0f;
    m.SetIdentity();
    spin.x = 0.0f; spin.y = 0.0f; spin.z = 0.0f;
    fn_80080810(obj, &m, &pos, &dir, &spin, tgt, item, 0, 0);
}
