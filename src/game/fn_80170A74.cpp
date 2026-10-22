#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0x3e7bb3e2,0x92100044=0x3ef79702,0x92100048=0x3f17239c,0x9210004c=0x3f6288d8,0x92100050=0x3ef5a7f9,0x92100054=0x3f583afb,0x92100058=0xbf71263a,0x9210005c=0xbd8ccf42,0x92100060=0x3f62ffa7,0x92000a64=0x425685fb,0x92000a68=0x431052fd,0x92000a6c=0xc30b3ef0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0xbd7d62e9,0x92100044=0xbf01c135,0x92100048=0x3db33e96,0x9210004c=0x3e176e7a,0x92100050=0xbf794919,0x92100054=0xbf1108cb,0x92100058=0xbee1cf60,0x9210005c=0x3f552b38,0x92100060=0x3f080d2b,0x92000a64=0xc2f515c0,0x92000a68=0x42d5f222,0x92000a6c=0xc3020b32
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0x3e708af2,0x92100044=0xbf3f2147,0x92100048=0xbf7f175e,0x9210004c=0x3f3e28c3,0x92100050=0xbf14c222,0x92100054=0xbf11ac74,0x92100058=0x3f76ffe6,0x9210005c=0x3f3eac3b,0x92100060=0xbed7c063,0x92000a64=0x432621d0,0x92000a68=0x4161ed5c,0x92000a6c=0x428009b7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0xbf172724,0x92100044=0x3f61c79b,0x92100048=0x3ec337a4,0x9210004c=0x3f6ee184,0x92100050=0x3f499882,0x92100054=0xbece0a48,0x92100058=0xbe8e243a,0x9210005c=0xbf2b07cf,0x92100060=0xbf35668f,0x92000a64=0xc31c8cb9,0x92000a68=0xc28f057e,0x92000a6c=0x42147a78
// ppcdiff-plain: off raw-bit inputs reach ~1e37 where the fused/unfused multiply-adds differ by 1 ulp and PPC_EXACTINT compares such magnitudes exactly; the moderate-value runs are exact to 1e-5
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_80406F88;   // degrees -> radians
extern float lbl_80365AF8[], lbl_80365AFC[];   // 0.0f, 1.0f
float fn_8018D424(float);
float fn_8018D25C(float);
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 matrix copy out a1=16 in a2=16
}

// out (4x4, rows of 4): the orientation of the first body node (3x3 at *(p)+0x40, no translation) turned by the
// euler angles at p+0xa64 (degrees): about X, then Z, then Y, each applied to the rows from the left.
extern "C" void fn_80170A74(char* p, F32* out) {
    float zero = lbl_80365AF8[0];
    float one = lbl_80365AFC[0];
    float ax = F(float, p, 0xa64) * lbl_80406F88;
    float ay = F(float, p, 0xa68) * lbl_80406F88;
    float az = F(float, p, 0xa6c) * lbl_80406F88;
    F32* B = (F32*)(F(char*, p, 0) + 0x40);
    out[0] = B[0]; out[1] = B[1]; out[2] = B[2]; out[3] = zero;
    out[4] = B[3]; out[5] = B[4]; out[6] = B[5]; out[7] = zero;
    out[8] = B[6]; out[9] = B[7]; out[10] = B[8]; out[11] = zero;
    out[12] = zero; out[13] = zero; out[14] = zero; out[15] = one;
    PORT_TEMP0(F32, T[16]);   // passed by address to guest code (guest stack on the host)
    PORT_TEMP0(F32, U[16]);
    float s = fn_8018D424(ax);
    float c = fn_8018D25C(ax);
    T[0] = out[0]; T[1] = out[1]; T[2] = out[2]; T[3] = zero;
    T[4] = c * out[4] + s * out[8]; T[5] = c * out[5] + s * out[9]; T[6] = c * out[6] + s * out[10]; T[7] = zero;
    T[8] = -s * out[4] + c * out[8]; T[9] = -s * out[5] + c * out[9]; T[10] = -s * out[6] + c * out[10]; T[11] = zero;
    T[12] = out[12]; T[13] = out[13]; T[14] = out[14]; T[15] = one;
    fn_8000FBA0(U, T);
    for (int i = 0; i < 16; i++) out[i] = U[i];
    s = fn_8018D424(az);
    c = fn_8018D25C(az);
    T[0] = c * out[0] + s * out[4]; T[1] = c * out[1] + s * out[5]; T[2] = c * out[2] + s * out[6]; T[3] = zero;
    T[4] = -s * out[0] + c * out[4]; T[5] = -s * out[1] + c * out[5]; T[6] = -s * out[2] + c * out[6]; T[7] = zero;
    T[8] = out[8]; T[9] = out[9]; T[10] = out[10]; T[11] = zero;
    T[12] = out[12]; T[13] = out[13]; T[14] = out[14]; T[15] = one;
    fn_8000FBA0(U, T);
    for (int i = 0; i < 16; i++) out[i] = U[i];
    s = fn_8018D424(ay);
    c = fn_8018D25C(ay);
    T[0] = -s * out[8] + c * out[0]; T[1] = -s * out[9] + c * out[1]; T[2] = -s * out[10] + c * out[2]; T[3] = zero;
    T[4] = out[4]; T[5] = out[5]; T[6] = out[6]; T[7] = zero;
    T[8] = c * out[8] + s * out[0]; T[9] = c * out[9] + s * out[1]; T[10] = c * out[10] + s * out[2]; T[11] = zero;
    T[12] = out[12]; T[13] = out[13]; T[14] = out[14]; T[15] = one;
    fn_8000FBA0(U, T);
    for (int i = 0; i < 16; i++) out[i] = U[i];
}
