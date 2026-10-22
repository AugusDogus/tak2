#include "port/types.h"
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
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
int fn_8030531C(char*, int, int);        // child of a quadtree node (0..3), above 0xff when there is none
int fn_8030562C(char* t, int node, int depth, float cx, float cz, float half, float x0, float z0, float x1, float z1);
}
static inline int Child(char* t, int node, int which, int depth, float cx, float cz, float h, float x0, float z0, float x1, float z1)
{
    int r = fn_8030531C(t, node, which);
    if (!(r > 0xff) && depth > 0)
        r = fn_8030562C(t, r, depth - 1, cx, cz, h, x0, z0, x1, z1);
    return r;
}
// Walks a quadtree (t) from `node` (centre cx/cz, half size `half`, `depth` levels left) through the children that
// the rectangle x0..x1 / z0..z1 overlaps, in the order low-z/low-x, low-z/high-x, high-z/low-x, high-z/high-x; the
// first result above 0x100 is returned, else 0xff.
extern "C" int fn_8030562C(char* t, int node, int depth, float cx, float cz, float half, float x0, float z0, float x1, float z1)
{
    bool zlo = !OGe(z0, cz) && OGt(z1, cz - half);
    bool zhi = !OGe(z0, cz + half) && OGt(z1, cz);
    bool xlo = !OGe(x0, cx) && OGt(x1, cx - half);
    bool xhi = !OGe(x0, cx + half) && OGt(x1, cx);
    float h = half * 0.5f;
    int r;
    if (zlo) {
        if (xlo) {
            r = Child(t, node, 0, depth, cx - h, cz - h, h, x0, z0, x1, z1);
            if (r > 0x100)
                return r;
        }
        if (xhi) {
            r = Child(t, node, 1, depth, cx + h, cz - h, h, x0, z0, x1, z1);
            if (r > 0x100)
                return r;
        }
    }
    if (zhi) {
        if (xlo) {
            r = Child(t, node, 2, depth, cx - h, cz + h, h, x0, z0, x1, z1);
            if (r > 0x100)
                return r;
        }
        if (xhi) {
            r = Child(t, node, 3, depth, cx + h, cz + h, h, x0, z0, x1, z1);
            if (r > 0x100)
                return r;
        }
    }
    return 0xff;
}
