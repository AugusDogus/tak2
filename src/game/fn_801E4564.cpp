#include "port/types.h"
extern "C" {
extern S32 lbl_80405BDC;
extern char lbl_803D55F4[];
extern char lbl_8037CB5C[], lbl_8037CB68[], lbl_8037CB78[], lbl_8037CB88[];
extern F32 lbl_8037CB94[], lbl_8037CB98[], lbl_8037CB9C[], lbl_8037CBA0[];
int fn_801E2198(void* o);
void fn_801E1DFC(void* g);
void fn_801E1E00(void* g, const char* s);
float fn_801E1E30(void* g, const char* a, const char* b);
void fn_801E4CF0(void* o, float f);
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_801E18B4(void* mem, const char* s, int v);
void fn_801E18E4(void* p, int flags);
void* memset(void* p, int c, unsigned n);
}
// Initialises the object state after a successful setup (fn_801E2198); returns 1 on success, 0 otherwise.
extern "C" int fn_801E4564(char* o)
{
    if (!fn_801E2198(o)) return 0;
    PORT_F(S32, o, 0x3f0) = 2;
    PORT_F(S32, o, 0x500) = 0;
    PORT_F(S32, o, 0x10) = PORT_F(S32, o, 0x10) | lbl_80405BDC;
    char* q = PORT_F(char*, o, 0x80);
    PORT_F(S32, q, 0x104) &= ~0x10000000;
    PORT_F(S32, o, 0x594) = 0;
    PORT_F(F32, o, 0x534) = PORT_F(F32, o, 0x4ec);
    PORT_F(S32, o, 0x538) = 0;
    PORT_F(S32, o, 0x51c) = 0;
    if (PORT_F(S32, o, 0x264)) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8037CB5C);
        float r = fn_801E1E30(lbl_803D55F4, lbl_8037CB68, lbl_8037CB78);
        if (r != lbl_8037CB94[0]) fn_801E4CF0(o, r);
    } else {
        fn_801E4CF0(o, lbl_8037CB98[0]);
    }
    char* m = fn_801E18B4(fn_801BB8D8(0x44), lbl_8037CB88, PORT_F(S32, PORT_F(char*, o, 0x80), 0xc));
    PORT_F(char*, o, 0x574) = m;
    int s = PORT_F(S32, m, 0);
    if (!s) {
        if (m) fn_801E18E4(m, 3);
        PORT_F(S32, o, 0x574) = s;
    }
    PORT_F(F32, o, 0x530) = lbl_8037CB9C[0];
    PORT_F(S32, o, 0x52c) = -1;
    PORT_F(S32, o, 0x4f0) = 1;
    PORT_F(F32, o, 0x590) = lbl_8037CBA0[0];
    PORT_F(F32, o, 0x58c) = lbl_8037CB98[0];
    char* a = o + 0x5a4;
    if (PORT_F(S32, a, 0x10)) {
        char* d = PORT_F(char*, o, 0x5a4);
        if (d) memset(d, 0, PORT_F(S32, a, 8) * 4);
    }
    PORT_F(S32, a, 4) = 0;
    PORT_F(S32, o, 0x514) = 0;
    PORT_F(S32, o, 0x4fc) = 1;
    PORT_F(S32, o, 0x4f4) = 0;
    PORT_F(S32, o, 0x4f8) = 0;
    PORT_F(S32, o, 0x504) = 0;
    PORT_F(S32, o, 0x50c) = 0;
    PORT_F(S32, o, 0x508) = 0;
    PORT_F(S32, o, 0x510) = 0;
    PORT_F(S32, o, 0x5c8) = 0;
    return 1;
}
