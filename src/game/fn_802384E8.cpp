// ppcdiff-run: PPC_RET=fn_80238BA0=0x81000000,fn_80238C88=0
// ppcdiff-run: PPC_RET=fn_80238BA0=0x81000000,fn_80238C88=5
// ppcdiff-run: PPC_RET=fn_80238BA0=0
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
void fn_8025D734(int g);
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_80238BA0(void* p);
float fn_8025BB94(int g);
char* fn_80238C88(char* h, int a, float f);   // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
void fn_80238BA4(char* h, int v);
}
// Creates the stream handle (stored at +0), opens it with the argument and returns 1 on success (else releases it).
extern "C" int fn_802384E8(char* o, int a)
{
    fn_8025D734(lbl_80405788);
    char* h = fn_80238BA0(fn_801BB8D8(1));
    PORT_F(char*, o, 0) = h;
    if (!h) return 0;
    float f = fn_8025BB94(lbl_80405788);
    char* r = fn_80238C88(h, a, f);
    if (!r) {
        char* c = PORT_F(char*, o, 0);
        if (c) fn_80238BA4(c, 3);
        PORT_F(char*, o, 0) = 0;
        return 0;
    }
    return 1;
}
