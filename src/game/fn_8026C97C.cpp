#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80382C68[];
extern const F32 lbl_80382C6C[];
extern const F32 lbl_80382C70[];
extern char lbl_80382EE0[];
extern F32 lbl_803D5768[];
extern F32 lbl_804057B8, lbl_804057BC, lbl_804057C0, lbl_804057C4, lbl_804057C8, lbl_804057CC;
void fn_8026BA3C(void*, const char*);   // r4 passes through from our second argument (PORT proto_asm 2026-10-06)
int fn_8026BB24(void*);
void fn_8026E158(void*);
}
extern "C" char* fn_8026C97C(char* o, const char* name, F32* pts, int n, int step, int flag)
{
    fn_8026BA3C(o, name);
    F(char*, o, 0x14) = lbl_80382EE0;
    if (!flag) {
        float K = lbl_80382C68[0];
        int a0 = (int)(pts[0] + K);
        int a1 = (int)(pts[1] + K);
        int a2 = (int)(pts[2] + K);
        F32* last = pts + (n * 3 - 3);
        int b0 = (int)(last[0] + K);
        int b1 = (int)(last[1] + K);
        int b2 = (int)(last[2] + K);
        if (a0 == b0 && a1 == b1 && a2 == b2)
            F(unsigned, o, 0xc) = F(unsigned, o, 0xc) | 2;
        else
            F(unsigned, o, 0xc) = F(unsigned, o, 0xc) & ~2u;
    } else
        F(unsigned, o, 0xc) = F(unsigned, o, 0xc) & ~2u;
    F(int, o, 0x20) = (n - 1) / step;
    if (fn_8026BB24(o))
        F(int, o, 0x18) = F(int, o, 0x20);
    else
        F(int, o, 0x18) = F(int, o, 0x20) + 1;
    int cnt = F(int, o, 0x18);
    F32* buf = (F32*)operator new[](cnt * 12);
    F(F32*, o, 0x1c) = buf;
    F(unsigned, o, 0xc) = F(unsigned, o, 0xc) | 4;
    for (int i = 0, k = 0; i < F(int, o, 0x18); i++, k += step) {
        F32* d = F(F32*, o, 0x1c) + i * 3;
        F32* s = pts + k * 3;
        d[0] = s[0];
        d[2] = s[2];
        d[1] = s[1];
    }
    int c2 = F(int, o, 0x20);
    F32* b2 = (F32*)operator new[](c2 * 0x1c);
    F(F32*, o, 0x24) = b2;
    F(unsigned, o, 0xc) = F(unsigned, o, 0xc) | 8;
    fn_8026E158(o);
    float one = lbl_80382C6C[0];
    float zero = lbl_80382C70[0];
    F(float, o, 0x30) = zero;
    F(float, o, 0x2c) = one;
    F(float, o, 0x28) = one;
    F(float, o, 0x38) = zero;
    F(float, o, 0x34) = zero;
    F(int, o, 0x50) = 0;
    F(float, o, 0x44) = zero;
    F(float, o, 0x3c) = zero;
    F(float, o, 0x40) = zero;
    F(int, o, 0x48) = 0;
    F(int, o, 0x4c) = 0;
    F32* v = F(F32*, o, 0x1c);
    float mn[3] = { v[0], v[1], v[2] };
    float mx[3] = { v[3], v[4], v[5] };
    int cc = F(int, o, 0x18);
    if (cc > 1) {
        F32* p = v + 3;
        for (int k = cc - 1; k != 0; k--) {
            for (int a = 0; a < 3; a++) {
                if (p[a] < mn[a])
                    mn[a] = p[a];
                else if (p[a] > mx[a])
                    mx[a] = p[a];
            }
            p += 3;
        }
    }
    if (mn[0] < lbl_804057BC) lbl_804057BC = mn[0];
    if (mx[0] > lbl_804057B8) lbl_804057B8 = mx[0];
    if (mn[2] < lbl_804057C4) lbl_804057C4 = mn[2];
    if (mx[2] > lbl_804057C0) lbl_804057C0 = mx[2];
    float f7 = lbl_804057B8, f9 = lbl_804057BC, f8 = lbl_804057C0, f10 = lbl_804057C4;
    float half = lbl_80382C68[0];
    if (f7 - f9 > f8 - f10) {
        float c = (f7 + f9) * half - (f8 + f10) * half;
        lbl_803D5768[0] = zero;
        lbl_803D5768[2] = c;
        lbl_804057CC = f9;
        lbl_804057C8 = f7;
    } else {
        float c = (f8 + f10) * half - (f7 + f9) * half;
        lbl_803D5768[2] = zero;
        lbl_803D5768[0] = c;
        lbl_804057CC = f10;
        lbl_804057C8 = f8;
    }
    return o;
}
