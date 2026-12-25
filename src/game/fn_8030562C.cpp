// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=8.0,f4=20.0,f5=-20.0,f6=2.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=5,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=8.0,f4=-20.0,f5=-1.0,f6=2.0,f7=-10.0,a3=0 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=-1.0,f5=20.0,f6=-10.0,f7=2.0,a3=0 PPC_RET=fn_8030531C=0x100,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=-1.0,f5=-1.0,f6=2.0,f7=-10.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=2.0,f4=-1.0,f5=-20.0,f6=2.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=5,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=8.0,f4=-1.0,f5=-1.0,f6=-10.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=2.0,f4=-20.0,f5=20.0,f6=30.0,f7=30.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=8.0,f4=-20.0,f5=-20.0,f6=-10.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0xff,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=2.0,f4=1.0,f5=-1.0,f6=2.0,f7=-10.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=2.0,f4=-1.0,f5=-1.0,f6=30.0,f7=-10.0,a3=0 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=2.0,f4=20.0,f5=-1.0,f6=2.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=2.0,f4=1.0,f5=-1.0,f6=-10.0,f7=-10.0,a3=2 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=2.0,f4=20.0,f5=-20.0,f6=-10.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=5,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=2.0,f4=-1.0,f5=-20.0,f6=30.0,f7=30.0,a3=2 PPC_RET=fn_8030531C=5,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=-20.0,f5=20.0,f6=30.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=5,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=2.0,f4=-1.0,f5=-1.0,f6=-10.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0x100,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=2.0,f4=-20.0,f5=-1.0,f6=2.0,f7=-10.0,a3=2 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=8.0,f4=20.0,f5=1.0,f6=2.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0x100,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=2.0,f4=20.0,f5=1.0,f6=-10.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=8.0,f4=20.0,f5=-20.0,f6=-10.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=-20.0,f5=-20.0,f6=2.0,f7=30.0,a3=2 PPC_RET=fn_8030531C=0x100,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=-1.0,f5=-20.0,f6=-10.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=2.0,f4=1.0,f5=-1.0,f6=30.0,f7=-10.0,a3=0 PPC_RET=fn_8030531C=0x200,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=8.0,f4=1.0,f5=-1.0,f6=30.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0xff,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=-20.0,f5=-1.0,f6=2.0,f7=2.0,a3=0 PPC_RET=fn_8030531C=5,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=8.0,f4=-20.0,f5=1.0,f6=2.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=5,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=8.0,f4=1.0,f5=-1.0,f6=-10.0,f7=2.0,a3=0 PPC_RET=fn_8030531C=0x100,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=-1.0,f5=-20.0,f6=30.0,f7=30.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=20.0,f5=1.0,f6=-10.0,f7=2.0,a3=0 PPC_RET=fn_8030531C=5,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=-20.0,f5=20.0,f6=2.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0xff,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=2.0,f4=20.0,f5=20.0,f6=-10.0,f7=-10.0,a3=2 PPC_RET=fn_8030531C=0x100,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=-5.0,f3=8.0,f4=1.0,f5=-20.0,f6=2.0,f7=30.0,a3=2 PPC_RET=fn_8030531C=5,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=8.0,f4=20.0,f5=-20.0,f6=-10.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=5,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=20.0,f5=-20.0,f6=30.0,f7=2.0,a3=0 PPC_RET=fn_8030531C=0xff,fn_8030562C=0xff
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=-1.0,f5=1.0,f6=-10.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=8.0,f4=1.0,f5=20.0,f6=-10.0,f7=2.0,a3=0 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=1.0,f5=-1.0,f6=-10.0,f7=30.0,a3=0 PPC_RET=fn_8030531C=0x200,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=10.0,f2=0.0,f3=2.0,f4=-20.0,f5=-20.0,f6=2.0,f7=30.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x200
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=8.0,f4=-1.0,f5=-20.0,f6=30.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0xff,fn_8030562C=0x101
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=-5.0,f3=8.0,f4=-1.0,f5=20.0,f6=2.0,f7=2.0,a3=2 PPC_RET=fn_8030531C=0x100,fn_8030562C=0x200
#include "port/types.h"
struct Patch;
extern "C" {
int fn_8030531C(Patch*, int, int);       // child of a quadtree node (0..3), above 0xff when there is none
int fn_8030562C(Patch* t, int node, float cx, float cz, float half, int depth, float x0, float z0, float x1, float z1);
}
// Walks a quadtree (t) from `node` (centre cx/cz, half size `half`, `depth` levels left) through the children that
// the rectangle x0..x1 / z0..z1 overlaps, in the order low-z/low-x, low-z/high-x, high-z/low-x, high-z/high-x; the
// first result above 0x100 is returned, else 0xff.
extern "C" int fn_8030562C(Patch* t, int node, float cx, float cz, float half, int depth, float x0, float z0, float x1, float z1)
{
    float xa = cx - half, xb = cx + half;
    float za = cz - half, zb = cz + half;
    bool zlo = z0 < cz && z1 > za;
    bool zhi = z0 < zb && z1 > cz;
    bool xlo = x0 < cx && x1 > xa;
    bool xhi = x0 < xb && x1 > cx;
    float h = half * 0.5f;
    if (zlo) {
        if (xlo) {
            int r = fn_8030531C(t, node, 0);
            if (r <= 0xff && depth > 0) r = fn_8030562C(t, r, cx - h, cz - h, h, depth - 1, x0, z0, x1, z1);
            if (r > 0x100) return r;
        }
        if (xhi) {
            int r = fn_8030531C(t, node, 1);
            if (r <= 0xff && depth > 0) r = fn_8030562C(t, r, cx + h, cz - h, h, depth - 1, x0, z0, x1, z1);
            if (r > 0x100) return r;
        }
    }
    if (zhi) {
        if (xlo) {
            int r = fn_8030531C(t, node, 2);
            if (r <= 0xff && depth > 0) r = fn_8030562C(t, r, cx - h, cz + h, h, depth - 1, x0, z0, x1, z1);
            if (r > 0x100) return r;
        }
        if (xhi) {
            int r = fn_8030531C(t, node, 3);
            if (r <= 0xff && depth > 0) r = fn_8030562C(t, r, cx + h, cz + h, h, depth - 1, x0, z0, x1, z1);
            if (r > 0x100) return r;
        }
    }
    return 0xff;
}
