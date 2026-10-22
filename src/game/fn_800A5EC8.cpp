#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801E2198=0
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
extern char lbl_803D55F4[];              // parameter set
extern char lbl_8035A6D0[];              // "teeter_info"
extern char lbl_8035A6DC[];              // "teeter_init_x_rotation"
extern char lbl_8035A6F4[];              // "init_xangle"
extern char lbl_8035A700[];              // "teeter_min_x_rotation"
extern char lbl_8035A718[];              // "min_xangle"
extern char lbl_8035A724[];              // "teeter_max_x_rotation"
extern char lbl_8035A73C[];              // "max_xangle"
extern char lbl_8035A748[];              // "teeter_init_z_rotation"
extern char lbl_8035A760[];              // "init_zangle"
extern char lbl_8035A76C[];              // "teeter_min_z_rotation"
extern char lbl_8035A784[];              // "min_zangle"
extern char lbl_8035A790[];              // "teeter_max_z_rotation"
extern char lbl_8035A7A8[];              // "max_zangle"
extern char lbl_8035A7B4[];              // "teeter_max_rotation_speed"
extern char lbl_8035A7D0[];              // "max_rotation_speed"
extern char lbl_8035A7E4[];              // "teeter_mass"
extern char lbl_8035A7F0[];              // "mass"
extern char lbl_8035A7F8[];              // "teeter_seesaw"
extern char lbl_8035A808[];              // "seesaw"
int fn_801E2198(char*);                  // base init
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);    // select section
int fn_801E1E04(char*, const char*, const char*);     // int parameter
float fn_801E1E30(char*, const char*, const char*);   // float parameter (3.39e38 when missing)
void fn_80205600(void*, float);          // set x rotation
void fn_80205704(void*, float);          // set z rotation
void fn_80204F30(char*);
unsigned fn_801BC6C4(void);              // milliseconds
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
#define MISSING 3.38999991291338e+38f
// Teeter board (seesaw) initialisation: default limits of +-20 degrees on both axes, mass 10, maximum rotation speed
// 10000, the board's facing plane (normal o+0x514 from the yaw o+0x2a4, distance o+0x520), then the "teeter_info"
// parameters override them (angles in degrees), the start time and a cleared push accumulator.
extern "C" S32 fn_800A5EC8(char* o)
{
    if (!fn_801E2198(o))
        return 0;
    float lim = lbl_80406F88 * 20.0f;
    float yaw = F(F32, o, 0x2a4);
    F(F32, o, 0x4f4) = 10.0f;
    F(F32, o, 0x50c) = 10000.0f;
    F(S32, o, 0x4ec) = 1;
    F(F32, o, 0x4f0) = 0.5f;
    F(F32, o, 0x500) = -lim;
    F(F32, o, 0x504) = lim;
    F(F32, o, 0x4f8) = -lim;
    F(F32, o, 0x4fc) = lim;
    F(F32, o, 0x510) = yaw;
    float ns = -fn_8018D424(yaw);
    float nc = -fn_8018D25C(F(F32, o, 0x510));
    F(F32, o, 0x514) = ns;
    F(F32, o, 0x51c) = nc;
    F(F32, o, 0x518) = 0.0f;
    F(F32, o, 0x544) = 0.0f;
    float d = Mulf(F(F32, o, 0x514), F(F32, o, 0x34)) + 0.0f + Mulf(nc, F(F32, o, 0x3c));
    F(S32, o, 0x560) = 0;
    F(S32, o, 0x538) = 0;
    F(F32, o, 0x53c) = 0.0f;
    F(F32, o, 0x520) = -d;
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, lbl_8035A6D0);
    float v = fn_801E1E30(lbl_803D55F4, lbl_8035A6DC, lbl_8035A6F4);
    if (!(v == MISSING)) {
        F(F32, o, 0x508) = v * lbl_80406F88;
        fn_80205600(o, F(F32, o, 0x508));
    }
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A700, lbl_8035A718);
    if (!(v == MISSING))
        F(F32, o, 0x4f8) = v * lbl_80406F88;
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A724, lbl_8035A73C);
    if (!(v == MISSING))
        F(F32, o, 0x4fc) = v * lbl_80406F88;
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A748, lbl_8035A760);
    if (!(v == MISSING))
        fn_80205704(o, v * lbl_80406F88);
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A76C, lbl_8035A784);
    if (!(v == MISSING))
        F(F32, o, 0x500) = v * lbl_80406F88;
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A790, lbl_8035A7A8);
    if (!(v == MISSING))
        F(F32, o, 0x504) = v * lbl_80406F88;
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A7B4, lbl_8035A7D0);
    if (!(v == MISSING))
        F(F32, o, 0x50c) = v * lbl_80406F88;
    v = fn_801E1E30(lbl_803D55F4, lbl_8035A7E4, lbl_8035A7F0);
    if (!(v == MISSING))
        F(F32, o, 0x4f4) = v;
    S32 seesaw = fn_801E1E04(lbl_803D55F4, lbl_8035A7F8, lbl_8035A808);
    if (!((float)seesaw == MISSING))
        F(S32, o, 0x4ec) = seesaw != 0 ? 1 : 0;
    fn_80204F30(o);
    F(U32, o, 0x54c) = fn_801BC6C4();
    F(F32, o, 0x554) = 0.0f;
    F(F32, o, 0x55c) = 0.0f;
    F(F32, o, 0x558) = 0.0f;
    F(S32, o, 0x550) = 0;
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=1,fn_801E1E04=0 PPC_RETF=fn_801E1E30=15.0 PPC_POKE=a1+0x2a4=0x3f000000,a1+0x34=0x40000000,a1+0x3c=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=1,fn_801E1E04=1 PPC_RETF=fn_801E1E30=3.38999991291338e+38 PPC_POKE=a1+0x2a4=0xbf800000,a1+0x34=0x40000000,a1+0x3c=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=1 PPC_POKE=a1+0x2a4=0x40000000,a1+0x34=0x41200000,a1+0x3c=0x40400000
