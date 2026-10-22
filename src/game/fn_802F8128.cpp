#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* memset(void*, int, unsigned);
extern int lbl_804060E8, lbl_804060EC, lbl_80406100, lbl_80406104, lbl_80406108;
extern F32 lbl_804060F4;
extern GP(void) lbl_804060E0;
extern GP(char) lbl_804060E4;
extern GP(F32) lbl_804060F0;
extern int lbl_804060FC, lbl_804060F8;
extern F32 lbl_803E74AC[];
extern const F32 lbl_8038A694[];
extern const F32 lbl_8038A698[];
extern const F32 lbl_80406F6C[];
void* fn_802BD850(void*);
void fn_802BD944(void*, int);
char* fn_802C0BCC(void*);
void fn_802C0C28(void*, int, int, void*);
void fn_802BDD68(void*, void*);
void fn_802BDA0C(void*, void*, unsigned);
void fn_802C0C7C(void*);
void fn_802C0E3C(void*);
float fn_8020CA60(void);
}
extern "C" void fn_802F8128(int w, int h, int mode, float f)
{
    lbl_804060E8 = w;
    lbl_804060EC = h;
    lbl_804060F4 = f;
    lbl_80406108 = 0;
    lbl_80406100 = mode;
    lbl_80406104 = 0;
    if (mode == 4)
        lbl_80406104 = 0x12;
    float one = lbl_8038A694[0];
    float zero = lbl_8038A698[0];
    F32* m = lbl_803E74AC;
    m[14] = zero;
    m[15] = one;
    m[0] = one;
    m[1] = zero; m[2] = zero; m[3] = zero; m[4] = zero;
    m[5] = one;
    m[6] = zero; m[7] = zero; m[8] = zero; m[9] = zero;
    m[10] = one;
    m[11] = zero; m[12] = zero; m[13] = zero;
    int row = 0;
    lbl_804060E0 = fn_802BD850(operator new(0x1c));
    fn_802BD944(lbl_804060E0, 0);
    int desc[8];
    memset(desc, 0, 0x20);
    desc[0] = 2;
    lbl_804060E4 = fn_802C0BCC(operator new(4));
    fn_802C0C28(lbl_804060E4, (lbl_804060E8 + 1) * (lbl_804060EC + 1), 9, desc);
    fn_802BDD68(lbl_804060E0, lbl_804060E4);
    S16* idx = (S16*)operator new[]((lbl_804060EC + 1) * 4);
    int base = 0;
    for (int r = 0; r < lbl_804060E8;) {
        int b0 = base;
        base = (b0 + 1) + lbl_804060EC;
        int nr = r + 1;
        for (int j = 0; j < lbl_804060EC + 1; j++) {
            idx[j * 2] = b0 + j;
            idx[j * 2 + 1] = base + j;
        }
        fn_802BDA0C(lbl_804060E0, idx, (unsigned short)((lbl_804060EC + 1) << 1));
        r = nr;
    }
    if (idx)
        operator delete[](idx);
    fn_802C0C7C(lbl_804060E4);
    for (int i = 0; i < lbl_804060E8 + 1; i++) {
        float fi = (float)i;
        for (int j = 0; j < lbl_804060EC + 1; j++) {
            float vx = fi / (float)lbl_804060E8;
            float vy = lbl_8038A694[0] - (float)j / (float)lbl_804060EC;
            float vz = lbl_8038A698[0];
            int ix = j + i * (lbl_804060EC + 1);
            char* V = F(char*, lbl_804060E4, 0);
            char* e = F(char*, V, 0x2c) + ix * F(int, V, 0x24);
            F(float, e, 0) = vx;
            F(float, e, 4) = vy;
            F(float, e, 8) = vz;
            char* V2 = F(char*, lbl_804060E4, 0);
            F(int, F(char*, V2, 0x2c) + ix * F(int, V2, 0x24), F(int, V2, 0x38)) = -1;
        }
    }
    lbl_804060F0 = (F32*)operator new[]((lbl_804060E8 + 1) * (lbl_804060EC + 1) * 4);
    for (int i = 0; i < lbl_804060E8 + 1; i++) {
        for (int j = 0; j < lbl_804060EC + 1; j++)
            lbl_804060F0[i * lbl_804060EC + j] = fn_8020CA60() * lbl_80406F6C[0];
    }
    fn_802C0E3C(lbl_804060E4);
    lbl_804060FC = -1;
    lbl_804060F8 = 1;
}
