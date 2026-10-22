#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* memset(void*, int, unsigned);
extern const F32 lbl_80384090[];
extern const F32 lbl_80384094[];
extern const F32 lbl_803840A0[];
extern const F32 lbl_803840A4[];
extern const F32 lbl_803840A8[];
extern const F32 lbl_803840AC[];
extern const F32 lbl_803840B0[];
extern S32 lbl_80406040[];
extern S32 lbl_8040604C[];
extern int lbl_80406048, lbl_80406054;
extern float lbl_80406040f[];
char* fn_802A0A78(void);
void* fn_801BA0CC(int, int);
char* fn_802C0BCC(void*);
char* fn_802BD850(void*);
void fn_802C0C28(void*, int, int, void*);
void fn_802C0C7C(void*);
void fn_802C0E3C(void*);
int fn_802B85E0(void);
void fn_802BD944(void*, int);
void fn_802BDD70(void*, int, int, int, int, int, int, int);
void fn_802BDD68(void*, void*);
void fn_802BDA0C(void*, void*, unsigned);
void fn_801BAC74(void*);
void fn_802A4D0C(int, int);
}
extern "C" char* fn_802A2830(char* tmpl, int ctx, int a5, S32* p6, int flag7, float f29, float f31, float f30, float f28)
{
    char* e = fn_802A0A78();
    if (!e)
        return 0;
    F(int, e, 0xc) = ctx;
    F(unsigned short, e, 8) = 0;
    F(char*, e, 0x64) = tmpl;
    if (p6)
        F(int, e, 0x68) = *p6;
    float K2 = lbl_80384094[0];
    float t = f31 * lbl_80384090[0];
    F(int, e, 0x80) = 0;
    F(float, e, 0x6c) = t;
    F(float, e, 0x7c) = K2;
    F(int, e, 0x78) = 0;
    if (tmpl)
        F(float, e, 0x40) = (float)F(unsigned char, tmpl, 2) * lbl_803840A0[0];
    else
        F(float, e, 0x40) = f30;
    int n = (int)(f29 * (F(float, e, 0x40) * lbl_803840A4[0]));
    if (a5)
        n = a5;
    if (f29 == lbl_803840A8[0])
        F(unsigned short, e, 8) = F(unsigned short, e, 8) | 0x100;
    if (tmpl)
        F(float, e, 0x84) = (float)F(unsigned char, tmpl, 3) * lbl_803840AC[0];
    else
        F(float, e, 0x84) = f28;
    if (tmpl)
        flag7 = (F(unsigned, tmpl, 0xc) >> 2) & 1;
    char* arr = (char*)fn_801BA0CC(n * 0x30, 8);
    F(char*, e, 0x34) = arr;
    F(int, e, 0x3c) = 0;
    F(int, e, 0x38) = n;
    for (int i = 0; i < n; i++)
        F(float, F(char*, e, 0x34), i * 0x30 + 0x2c) = lbl_803840A8[0];
    F(char*, e, 0x48) = fn_802C0BCC(operator new(4));
    F(char*, e, 0x44) = fn_802BD850(operator new(0x1c));
    int desc[8];
    memset(desc, 0, 0x20);
    desc[0] = 2;
    int n2 = n + n;
    fn_802C0C28(F(char*, e, 0x48), n2, 1, desc);
    fn_802C0C7C(F(char*, e, 0x48));
    if (0 < n2) {
        int c40 = lbl_80406048;
        int c4c = lbl_80406054;
        for (int i = 0; i < n2; i += 2) {
            if (c40 == 0) {
                ((F32*)lbl_80406040)[0] = K2;
                c40 = 1;
                ((F32*)lbl_80406040)[1] = K2;
            }
            if (c4c == 0) {
                ((F32*)lbl_8040604C)[0] = lbl_803840A8[0];
                c4c = 1;
                ((F32*)lbl_8040604C)[1] = K2;
            }
            char* V = F(char*, F(char*, e, 0x48), 0);
            char* d0 = F(char*, V, 0x2c) + (i * F(int, V, 0x24) + F(int, V, 0x44));
            F(int, d0, 0) = lbl_80406040[0];
            F(int, d0, 4) = lbl_80406040[1];
            char* V2 = F(char*, F(char*, e, 0x48), 0);
            char* d1 = F(char*, V2, 0x2c) + ((i + 1) * F(int, V2, 0x24) + F(int, V2, 0x44));
            F(int, d1, 0) = lbl_8040604C[0];
            F(int, d1, 4) = lbl_8040604C[1];
        }
        lbl_80406054 = c4c;
        lbl_80406048 = c40;
    }
    fn_802C0E3C(F(char*, e, 0x48));
    int tex;
    if (tmpl)
        tex = F(unsigned short, tmpl, 6);
    else
        tex = fn_802B85E0();
    F(float, e, 0x74) = lbl_803840A8[0];
    F(float, e, 0x70) = lbl_803840A8[0];
    if (tmpl) {
        F(float, e, 0x70) = (float)F(unsigned char, tmpl, 4) * lbl_803840B0[0];
        F(float, e, 0x74) = (float)F(unsigned char, tmpl, 5) * lbl_803840B0[0];
    }
    fn_802BD944(F(char*, e, 0x44), 0);
    fn_802BDD70(F(char*, e, 0x44), 0, (short)tex, 3, 1, 1, 1, flag7 ? 8 : 1);
    fn_802BDD68(F(char*, e, 0x44), F(char*, e, 0x48));
    S16* idx = (S16*)fn_801BA0CC(n2 * 2, 8);
    for (int i = 0; i < n2; i++)
        idx[i] = i;
    fn_802BDA0C(F(char*, e, 0x44), idx, (unsigned short)n2);
    fn_801BAC74(idx);
    fn_802A4D0C(F(int, e, 0), 0);
    return e;
}
