#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=2,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=2,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=4,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=4,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=2,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=2,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=4,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=4,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=3,a4=1 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=3,a4=1 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1,a4=3 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=1,a4=3 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
#include "math/vec.h"
#include "game/cross.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A0E8[];
extern const F32 lbl_8038A0EC[];
}
static inline F32* Cell(char* g, int x, int y)
{
    if (x >= 0 && x < F(int, g, 0x94) && y >= 0 && y < F(int, g, 0x98))
        return (F32*)(F(char*, F(char*, g, 0xac), 0x2c) + (x + y * F(int, g, 0x94)) * F(int, F(char*, g, 0xac), 0x24));
    return 0;
}
// Surface normal of a grid vertex: normalised sum of the cross products of consecutive neighbour offsets.
extern "C" Vec3f fn_802E4ED0(char* g, int x, int y)
{
    float zero = lbl_8038A0E8[0];
    Vec3f acc(zero, zero, zero);
    F32* pos = (F32*)(F(char*, F(char*, g, 0xac), 0x2c) + (x + y * F(int, g, 0x94)) * F(int, F(char*, g, 0xac), 0x24));
    F32* n[8];
    n[0] = Cell(g, x + 1, y);
    n[1] = Cell(g, x + 1, y + 1);
    n[2] = Cell(g, x, y + 1);
    n[3] = Cell(g, x - 1, y + 1);
    n[4] = Cell(g, x - 1, y);
    n[5] = Cell(g, x - 1, y - 1);
    n[6] = Cell(g, x, y - 1);
    n[7] = Cell(g, x + 1, y - 1);
    Vec3f D[8];
    for (int k = 0; k < 8; k++) {
        if (n[k])
            D[k] = Vec3f(n[k][0] - pos[0], n[k][1] - pos[1], n[k][2] - pos[2]);
    }
    for (int k = 0; k < 8; k++) {
        int j = (k + 1) & 7;
        if (n[k] && n[j]) {
            Vec3f c = Cross(D[k], D[j]);
            acc = Vec3f(acc.x + c.x, acc.y + c.y, acc.z + c.z);
        }
    }
    float sx = acc.x * acc.x;
    float sy = acc.y * acc.y;
    float sz = acc.z * acc.z;
    float len = fn_8018CF54((sx + sy) + sz);
    float inv = lbl_8038A0EC[0] / len;
    return Vec3f(acc.x * inv, acc.y * inv, acc.z * inv);
}
