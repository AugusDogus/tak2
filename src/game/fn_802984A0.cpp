#include "port/types.h"
// ppcdiff-plain: off random e is unaligned (e=2) so the original/ours overlapping partial-word stores differ only by order; real e is an aligned pool entry
// ppcdiff-run: PPC_RET=fn_80298F88=0x91500000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383D14[];
extern const F32 lbl_80383D18[];
extern char lbl_803D6F68[];
char* fn_80298F88(void);
int fn_802BFB58(int id);
int fn_802BFBEC(int);
void fn_801BBC00(void*, void*);
}
// Row-vector point transform by a 4x4 matrix; term order of the original (middle term first).
static inline Vec3f Xf(const F32* M, const Vec3f& v)
{
    float x = v.y * M[4];
    x = v.x * M[0] + x;
    x = v.z * M[8] + x;
    float y = v.y * M[5];
    y = v.x * M[1] + y;
    y = v.z * M[9] + y;
    float z = v.y * M[6];
    z = v.x * M[2] + z;
    z = v.z * M[10] + z;
    return Vec3f(x + M[12], y + M[13], z + M[14]);
}
extern "C" int fn_802984A0(char* o, int id)
{
    char* e = fn_80298F88();
    if (!e)
        return 0;
    float ax = lbl_80383D14[0];
    F(char*, e, 4) = o;
    F(unsigned short, e, 8) = id;
    const F32* M = (const F32*)(o + 0x10);
    Vec3f P(ax * M[0] + M[8] + M[12], ax * M[1] + M[9] + M[13], ax * M[2] + M[10] + M[14]);
    F(Vec3f, e, 0x48) = P;
    Vec3f t(M[12], M[13], M[14]);
    Vec3f pe = F(Vec3f, e, 0x48);
    float d = (pe * t).Ref().Sum();
    F(float, e, 0x54) = -d;
    F(Vec3f, e, 0xc) = F(Vec3f, o, 0x50);
    const F32* W = F(const F32*, o, 0x78);
    F(Vec3f, e, 0x30) = Vec3f(W[1], W[2], W[3]);
    F(float, e, 0x30) = F(const F32*, o, 0x78)[8];
    F(Vec3f, e, 0x3c) = Vec3f(W[1], W[2], W[3]);
    F(float, e, 0x3c) = F(const F32*, o, 0x78)[5];
    F(Vec3f, e, 0x18) = Vec3f(W[1], W[2], W[3]);
    F(float, e, 0x1c) = F(const F32*, o, 0x78)[9];
    F(Vec3f, e, 0x24) = Vec3f(W[1], W[2], W[3]);
    F(float, e, 0x28) = F(const F32*, o, 0x78)[6];
    F(Vec3f, e, 0x30) = Xf(M, F(Vec3f, e, 0x30));
    F(Vec3f, e, 0x3c) = Xf(M, F(Vec3f, e, 0x3c));
    F(Vec3f, e, 0x18) = Xf(M, F(Vec3f, e, 0x18));
    F(Vec3f, e, 0x24) = Xf(M, F(Vec3f, e, 0x24));
    F(int, e, 0x98) = fn_802BFB58(id);
    F(int, e, 0x9c) = fn_802BFBEC(id);
    fn_801BBC00(lbl_803D6F68, e);
    return F(int, e, 0xa0);
}
