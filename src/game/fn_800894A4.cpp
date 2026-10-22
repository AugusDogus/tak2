// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0
// ppcdiff-run: PPC_RET=fn_801E1F28=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_803D53E4[];              // scene node table
extern char lbl_80355390[], lbl_80355334[], lbl_8035539C[], lbl_803553A4[], lbl_80355348[];   // setting names
extern char lbl_803552A0[];              // their default
extern float lbl_803553AC[];              // 0.0, fourth setting for fn_8028A9C0
char* fn_801CBA50(char*, char*, int, int);
float fn_801E1E30(char*, const char*, const char*);    // float setting
char* fn_801E1F28(char*);
void fn_8028A9C0(Vec3f*, Vec3f*, Vec3f*, int, float, float, float, float);   // in a1=3 a2=3 a3=3
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// p = v * M + T for the node matrix (rows at +0x10, +0x20, +0x30, translation at +0x40).
static inline void Xf(char* node, float x, float y, float z, Vec3f* o)
{
    const F32* m = &F(F32, node, 0x10);
    float ox = z * m[8] + (x * m[0] + Mulf(y, m[4])) + m[12];
    float oy = z * m[9] + (x * m[1] + Mulf(y, m[5])) + m[13];
    float oz = z * m[10] + (x * m[2] + Mulf(y, m[6])) + m[14];
    o->x = ox;
    o->y = oy;
    o->z = oz;
}
// Level light/fog volume from a marker node (named by the level settings): its origin and two points along its
// forward axis at the two configured distances (measured with the node's translation zeroed, which is left that
// way) go to fn_8028A9C0 together with three more settings.
extern "C" void fn_800894A4(void)
{
    char* nm = fn_801E1F28(lbl_803D55F4);
    if (nm == 0)
        return;
    char* node = fn_801CBA50(lbl_803D53E4, nm, 0, 0);
    if (node == 0)
        return;
    float d1 = fn_801E1E30(lbl_803D55F4, lbl_80355390, lbl_803552A0);
    float d2 = fn_801E1E30(lbl_803D55F4, lbl_80355334, lbl_803552A0);
    float a = fn_801E1E30(lbl_803D55F4, lbl_8035539C, lbl_803552A0);
    float b = fn_801E1E30(lbl_803D55F4, lbl_803553A4, lbl_803552A0);
    float c = fn_801E1E30(lbl_803D55F4, lbl_80355348, lbl_803552A0);
    volatile float fx = 0.0f, fz = 1.0f, fy = 0.0f;
    volatile float zx = 0.0f, zy = 0.0f, zz = 0.0f;
    PORT_TEMP0(Vec3f, p0);
    PORT_TEMP0(Vec3f, p1);
    PORT_TEMP0(Vec3f, p2);
    float z0 = zx;
    p0.x = z0 * F(F32, node, 0x10) + F(F32, node, 0x40);
    p0.y = z0 * F(F32, node, 0x14) + F(F32, node, 0x44);
    p0.z = z0 * F(F32, node, 0x18) + F(F32, node, 0x48);
    F(F32, node, 0x40) = z0;
    F(F32, node, 0x44) = zy;
    F(F32, node, 0x48) = zz;
    float gx = fx, gy = fy, gz = fz;
    float ax = Mulf(gx, d1), ay = Mulf(gy, d1), az = Mulf(gz, d1);
    float bz = Mulf(gz, d2), bx = Mulf(gx, d2), by = Mulf(gy, d2);
    Xf(node, ax, ay, az, &p1);
    Xf(node, bx, by, bz, &p2);
    fn_8028A9C0(&p0, &p1, &p2, 0, a, b, c, lbl_803553AC[0]);
}
