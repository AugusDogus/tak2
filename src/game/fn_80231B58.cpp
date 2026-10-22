#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802323FC=0 PPC_FEWVALS=2
// ppcdiff-plain: off in the no-attribute path (d->0x18 == 0) the original stores an uninitialised register to c+0x74; that word is ignored in the first run, the second run covers the attribute path
// ppcdiff-run: PPC_IGNORE=a1+0x74
// ppcdiff-run: PPC_POKE=a2+0x18=0x92400000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F84;               // minimum squared length (1e-7)
float fn_8018D35C(float);                // floorf
int fn_8021D9C8(char* box, char* a, char* b);
int fn_802323FC(char* c);
}

// Set up a swept query/projectile record c from the definition d (q = d->4): copy the bounds
// (+0x40..0x4c), midpoint/half extent from the segment (+0x0 .. +0xc), snap the start to the cell
// grid of size 2*c[0x4c]/2^c[0x54], unpack the attribute words (mask, 8 slots) from d->0x18 into c+0x70.., then
// let fn_802323FC place it; on failure drop the owner's reference stamp at +0x774.
extern "C" int fn_80231B58(char* c, char* d, int x) {
    char* q = F(char*, d, 4);
    F(Vec3f, c, 0x40) = F(Vec3f, q, 0x1c);
    F(float, c, 0x4c) = F(float, q, 0x28);
    F(int, c, 0x50) = F(int, d, 0x18);
    F(int, c, 0x54) = F(int, F(char*, d, 4), 0x34);
    F(int, c, 0x58) = x;
    const Vec3f& a = F(Vec3f, c, 0x0);
    const Vec3f& b = F(Vec3f, c, 0xc);
    Vec3f diff = b - a;
    if ((diff * diff).Ref().Sum() < lbl_80406F84) return 0;
    if (fn_8021D9C8(c + 0x40, c, c + 0xc) == 0) return 0;
    Vec3f s = a + b;
    F(Vec3f, c, 0x18) = s * 0.5f;
    F(Vec3f, c, 0x24) = b - F(Vec3f, c, 0x18);
    float n = (float)(1 << F(int, c, 0x54));
    float r = F(float, c, 0x4c);
    F(float, c, 0x3c) = r / n + r / n;
    float cell = r / n + r / n;
    float inv = 1.0f / cell;
    Vec3f lo(F(float, c, 0x40) - r, F(float, c, 0x44) - r, F(float, c, 0x48) - r);
    Vec3f rel = a - lo;
    Vec3f g(rel.x * inv, rel.y * inv, rel.z * inv);
    float half = cell * 0.5f;
    g.x = fn_8018D35C(g.x) * cell + half;
    g.y = fn_8018D35C(g.y) * cell + half;
    g.z = fn_8018D35C(g.z) * cell + half;
    F(Vec3f, c, 0x30) = g + lo;
    F(int, c, 0x5c) = 0;
    F(int, c, 0x6c) = 0;
    F(int, c, 0x770) = 0;
    int hw = 0;
    int ptrw = 0;
    int slots[8];
    char* at = F(char*, c, 0x50);
    if (at) {
        unsigned mask = F(unsigned short, at, 0);
        hw = F(unsigned short, at, 2);
        ptrw = (int)(at + 4);
        S32* vp = (S32*)(at + 4 + hw * 4);
        for (int i = 0; i < 8; i++) {
            slots[i] = (mask & 1) ? *vp++ : 0;   // andi. clobbers the carried value: unset bits give 0
            mask >>= 1;
        }
    } else {
        for (int i = 0; i < 8; i++) slots[i] = 0;
    }
    Vec4f box = F(Vec4f, c, 0x40);
    F(int, c, 0x70) = hw;
    F(int, c, 0x74) = ptrw;
    for (int i = 0; i < 8; i++) F(int, c, 0x78 + i * 4) = slots[i];
    F(Vec4f, c, 0x98) = box;
    F(int, d, 0x1c) = F(int, d, 0x1c) + 1;
    if (F(int, d, 0x1c) == 0) {
        for (int i = 0; i < F(int, d, 0x24); i++) F(int, F(char*, d, 0x20), i * 0x24) = 0;
        F(int, d, 0x1c) = 1;
    }
    if (fn_802323FC(c) != 0) return 1;
    char* o = F(char*, c, 0x774);
    if (o) {
        int stamp = F(int, c, 0x780);
        if (stamp && stamp == F(int, o, 0x18)) {
            int v = (stamp & 0x7fffffff) + 1;
            F(int, o, 0x18) = v;
            if (v < 0) F(int, o, 0x18) = 0;
        }
    }
    F(int, c, 0x780) = 0;
    return 0;
}
