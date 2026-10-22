#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "game/vtab.h"
struct Gx { char pad[8]; VS1(a) virtual void S1(); virtual void S2(int, int, int, int); };
struct GxB { char pad[8]; virtual void D(); virtual void S1(); virtual void S2(int, int, int, int); };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(GxB) lbl_80405914[];
}
extern "C" void fn_802C5E48(char* o, unsigned char b0, signed char b1)
{
    if (F(int, o, 0x74)) {
        S32* L = (S32*)(o + 0x58);
        int x0 = L[0];
        int w = L[2];
        int y0 = F(int, o, 0x5c);
        int pitch = F(int, o, 0x80);
        int skip = pitch - (w - x0) * 2;
        int x = x0;
        int y = y0;
        if (F(int, o, 0x84)) {
            x = 0;
            y = 0;
        }
        char* p = F(char*, o, 0x7c) + x * 2 + y * pitch;
        GxB* g = lbl_80405914[0];
        if (g)
            g->S1();
        int yy = y0;
        if (yy < F(int, o, 0x64)) {
            do {
                int n = 0;
                if (L[2] - F(int, o, 0x58) > 0) {
                    do {
                        p[0] = b0;
                        n++;
                        p[1] = b1;
                        p += 2;
                    } while (n < L[2] - F(int, o, 0x58));
                }
                yy++;
                p += skip;
            } while (yy < F(int, o, 0x64));
        }
        g = lbl_80405914[0];
        if (g)
            g->S2(0, 0, 0x4f, 0x2a);
        F(int, o, 0x68) = F(int, o, 0x58);
        F(int, o, 0x6c) = F(int, o, 0x5c);
    }
}
