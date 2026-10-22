// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=1
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=5
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=1 PPC_POKE=0x92200030=0,0x92200038=0
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=1 PPC_POKE=0x92200030=0xbf800000,0x92200038=0x3f000000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=0 PPC_POKE=0x92200030=0x3f800000,0x92200038=0xbf000000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0
// ppcdiff-run: PPC_RET=fn_801E1F28=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_803D53E4[];              // scene node table
extern char lbl_80355318[];              // setting name
extern char lbl_803552A0[];              // its default
extern char* lbl_80404F64;               // game globals
float fn_8018BDD4(float);                // acos
float fn_8018CF54(float);                // sqrt
char* fn_801CBA50(char*, char*, int, int);
int fn_801E1E04(char*, const char*, const char*);
char* fn_801E1F28(char*);
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Reads a start marker: the scene node named by the level settings gives a position (its origin) and a heading (the
// angle of its flattened forward axis from +z, negative when it points to -x), stored in the game globals' start
// slot 0 or 1 (+0x54 positions, +0x6c headings) chosen by a setting.
extern "C" void fn_80088F34(void)
{
    char* nm = fn_801E1F28(lbl_803D55F4);
    if (nm == 0)
        return;
    char* node = fn_801CBA50(lbl_803D53E4, nm, 0, 0);
    if (node == 0)
        return;
    volatile float zx = 0.0f, zy = 0.0f, zz = 0.0f;
    volatile float fx = 0.0f, fz = 1.0f, fy = 0.0f;
    float y0 = zy, x0 = zx, z0 = zz;
    float px = z0 * F(F32, node, 0x30) + (x0 * F(F32, node, 0x10) + Mulf(y0, F(F32, node, 0x20))) + F(F32, node, 0x40);
    float py = z0 * F(F32, node, 0x34) + (x0 * F(F32, node, 0x14) + Mulf(y0, F(F32, node, 0x24))) + F(F32, node, 0x44);
    float pz = z0 * F(F32, node, 0x38) + (x0 * F(F32, node, 0x18) + Mulf(y0, F(F32, node, 0x28))) + F(F32, node, 0x48);
    float dx = F(F32, node, 0x30), dz = F(F32, node, 0x38), dy = 0.0f;
    if (!OGe(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz), 0.000009999999747378752f)) {
        dx = 0.0f;
        dz = 1.0f;
        dy = 0.0f;
    }
    float inv = 1.0f / fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    dz = Mulf(dz, inv);
    dx = Mulf(dx, inv);
    dy = Mulf(dy, inv);
    int i = fn_801E1E04(lbl_803D55F4, lbl_80355318, lbl_803552A0);
    if (i > 1)
        i = 0;
    char* g = lbl_80404F64;
    F(F32, g + 0x54, i * 12) = px;
    F(F32, g + 0x5c, i * 12) = pz;
    F(F32, g + 0x58, i * 12) = py;
    float c = Mulf(dx, fx) + Mulf(dy, fy) + Mulf(dz, fz);
    if (!OGe(c, -1.0f))
        c = -1.0f;
    if (!OLe(c, 1.0f))
        c = 1.0f;
    F(F32, g + 0x6c, i * 4) = fn_8018BDD4(c);
    if (!OGe(dx, 0.0f)) {
        char* g2 = lbl_80404F64;
        F(F32, g2 + 0x6c, i * 4) = -F(F32, g2 + 0x6c, i * 4);
    }
}
