#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80344EA0[];
extern char lbl_8037FE18[];
extern S32 lbl_80406FD8, lbl_80406FE8, lbl_80406FEC, lbl_80406FF0, lbl_80406FF4, lbl_80406FF8;
void fn_802250D8(void*);  // out a1=32
}
static inline void Rel(char* L)
{
    if (F(int, L, 0x70)) {
        char* P = F(char*, L, 0x18);
        int x74 = F(int, L, 0x74);
        float f78 = F(float, L, 0x78);
        if (F(int, P, 0x30)) {
            if (F(char*, P, 0x2c) == L) {
                int m = lbl_80406FD8;
                F(int, P, 0x2c) = x74;
                int k = F(int, P, 0x1c) & m;
                if (k == 0x20)
                    F(float, P, 0x20) = f78;
                else if (k == 0x10)
                    F(float, P, 0x24) = f78;
                else if (k == 0x30)
                    F(float, P, 0x28) = f78;
            }
        }
    }
}
extern "C" int fn_802C3820(char* o, char* ctx, char* out)
{
    int Lw[32];
    char* L = (char*)Lw;
    int m = lbl_80406FD8;
    int k0 = F(int, ctx, 0x1c) & m;
    F(char*, L, 0x10) = lbl_80344EA0;
    F(int, L, 0) = 0;
    F(char*, L, 0x10) = lbl_8037FE18;
    F(int, ctx, 0x30) = 1;
    F(int, ctx, 0x2c) = 0;
    int best = -1;
    F(int, L, 0x14) = 1;
    F(int, L, 0x18) = 0;
    F(int, L, 0x1c) = 0;
    F(int, L, 0x70) = 0;
    F(int, L, 0x20) = 0;
    if (k0 == 0x10)
        F(float, ctx, 0x28) = F(float, ctx, 0x24);
    else if (k0 == 0x20)
        F(float, ctx, 0x28) = F(float, ctx, 0x20);
    int arg = F(int, o, 4);
    Rel(L);
    F(int, L, 0x1c) = arg;
    F(int, L, 0x20) = 0;
    F(int, L, 0x70) = 0;
    F(char*, L, 0x18) = ctx;
    fn_802250D8(L);
    if (F(int, L, 0x24)) {
        for (unsigned i = 0; i < F(unsigned, o, 0xc); i++) {
            int rec = (int)(F(char*, o, 8) + i * 0x5c + 4);
            Rel(L);
            F(int, L, 0x1c) = rec;
            F(int, L, 0x70) = 0;
            F(int, L, 0x20) = 0;
            F(char*, L, 0x18) = ctx;
            fn_802250D8(L);
            int hit = F(int, L, 0x24);
            if (hit) {
                F(int, out, 0x18) = F(int, L, 0x18);
                F(int, out, 0x1c) = F(int, L, 0x1c);
                int fl = F(int, L, 0x20);
                F(int, out, 0x20) = fl;
                if (fl & lbl_80406FE8) {
                    F(int, out, 0x24) = hit;
                    F(int, out, 0x28) = F(int, L, 0x28);
                    F(int, out, 0x2c) = F(int, L, 0x2c);
                    F(int, out, 0x30) = F(int, L, 0x30);
                    F(float, out, 0x34) = F(float, L, 0x34);
                    F(int, out, 0x38) = F(int, L, 0x38);
                    F(float, out, 0x3c) = F(float, L, 0x3c);
                }
                if (F(int, out, 0x20) & lbl_80406FEC) {
                    F(int, out, 0x40) = F(int, L, 0x40);
                    F(int, out, 0x44) = F(int, L, 0x44);
                    F(int, out, 0x48) = F(int, L, 0x48);
                }
                if (F(int, out, 0x20) & lbl_80406FF0) {
                    F(int, out, 0x4c) = F(int, L, 0x4c);
                    F(int, out, 0x50) = F(int, L, 0x50);
                    F(int, out, 0x54) = F(int, L, 0x54);
                }
                if (F(int, out, 0x20) & lbl_80406FF4) {
                    F(int, out, 0x58) = F(int, L, 0x58);
                    F(int, out, 0x5c) = F(int, L, 0x5c);
                    F(int, out, 0x60) = F(int, L, 0x60);
                }
                if (F(int, out, 0x20) & lbl_80406FF8) {
                    F(int, out, 0x64) = F(int, L, 0x64);
                    F(int, out, 0x68) = F(int, L, 0x68);
                    F(int, out, 0x6c) = F(int, L, 0x6c);
                }
                F(int, out, 0x70) = 0;
                best = i;
            }
        }
    }
    F(int, ctx, 0x30) = 0;
    int k = F(int, ctx, 0x1c) & lbl_80406FD8;
    if (k == 0x10) {
        float a = F(float, ctx, 0x24);
        float b = F(float, ctx, 0x28);
        F(float, ctx, 0x28) = a;
        F(float, ctx, 0x24) = b;
    } else if (k == 0x20) {
        float a = F(float, ctx, 0x20);
        float b = F(float, ctx, 0x28);
        F(float, ctx, 0x28) = a;
        F(float, ctx, 0x20) = b;
    }
    F(char*, L, 0x10) = lbl_8037FE18;
    Rel(L);
    F(char*, L, 0x10) = lbl_80344EA0;
    return best;
}
