#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-plain: off a pool count of 0 makes the original store an uninitialised word as the pool head (NpGrow, see game/nodepool.h)
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_RET=fn_8023AAC0=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_RET=fn_8023AAC0=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/nodepool.h"
extern "C" {
extern F32 lbl_80380A58[];   // 0.0f
extern GP(char) lbl_80405750;     // scene manager
extern S32 lbl_80405BBC;
int fn_8023AAC0(char*, int);
float fabsf(float);
}

// The level-of-detail node of an object's component c: none when flag 0x20, the single node, or one of three chosen by
// the distance (always 0.0 here, so the first/second/third by the thresholds at +8/+0xc).
static inline char* Lod(char* c) {
    float k = lbl_80380A58[0];
    if (F(unsigned char, c, 1) & 0x20) return 0;
    if ((F(unsigned short, c, 2) & 4) == 0) return F(char*, c, 0x78);
    char* p = F(char*, c, 0x78);
    if (!(k >= F(float, p, 8))) return F(char*, p, 0);
    if (!(k >= F(float, p, 0xc))) return F(char*, p, 4);
    return F(char*, p, 8);
}

// Set up the collision box of object o from its LOD bounds (extent = max(|min|, |max|) per axis, stored at +0x148 with
// its negation at +0x13c and the length at +0x154), then register it in the scene: a 0x20-byte node
// {0 0 0 0, 0, owner} from the scene's NodePool (+0x10e4 scene, pool +0x40) is appended to the scene's array at +0x50.
extern "C" int fn_802503A4(char* o, int pa4) {
    if (!fn_8023AAC0(o, pa4)) return 0;
    char* c = F(char*, o, 0x80);
    if (Lod(c)) {
        char* lod = Lod(c);
        Vec3f a = Vec3f(fabsf(F(float, lod, 0x14)), fabsf(F(float, lod, 0x18)), fabsf(F(float, lod, 0x1c)));
        Vec3f b = Vec3f(fabsf(F(float, lod, 0x20)), fabsf(F(float, lod, 0x24)), fabsf(F(float, lod, 0x28)));
        float mx = b.x;
        if (a.x > b.x) mx = a.x;
        float my = b.y;
        if (a.y > b.y) my = a.y;
        float mz = b.z;
        if (a.z > b.z) mz = a.z;
        Vec3f h = Vec3f(mx, my, mz);
        F(Vec3f, o, 0x148) = h;
        Vec3f nh = Vec3f(-F(float, o, 0x148), -F(float, o, 0x14c), -F(float, o, 0x150));
        F(Vec3f, o, 0x13c) = nh;
        F(float, o, 0x154) = F(Vec3f, o, 0x148).Length();
    }
    char* sc = F(char*, lbl_80405750, 0x10e4);
    NodePool* pl = (NodePool*)(sc + 0x40);
    char* node = NpAlloc(pl, 0x20);
    if (node) {
        F(int, node, 0x10) = 0;
        F(float, node, 0xc) = lbl_80380A58[0];
        F(float, node, 0) = lbl_80380A58[0];
        F(float, node, 4) = lbl_80380A58[0];
        F(float, node, 8) = lbl_80380A58[0];
        F(char*, node, 0x14) = o;
        char* nd = node;
        NpAddBlock(F(Array<GP(char)>*, sc, 0x50), nd);
    }
    F(int, o, 0x134) = lbl_80405BBC;
    return 1;
}
