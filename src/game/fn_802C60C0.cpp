#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000074=1,0x92000070=0,0x92000058=2,0x92000060=6,0x9200005c=2,0x92000064=6,0x92000080=0x20,0x92000084=0,0x9200007c=0x92800000,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x92000074=1,0x92000070=0,0x92000058=2,0x92000060=6,0x9200005c=2,0x92000064=8,0x92000080=0x20,0x92000084=1,0x9200007c=0x92800000,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x92000074=1,0x92000070=0,0x92000058=2,0x92000060=6,0x9200005c=2,0x92000064=6,0x92000080=0x20,0x92000084=0,0x9200007c=0x92800000,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000074=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000074=1,0x92000070=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct GxB { char pad[8]; virtual void D(); virtual void S1(); virtual void S2(int, int, int, int); };
extern "C" {
extern GP(GxB) lbl_80405914[];
void* memcpy(void*, const void*, ...);
void fn_802C5E48(char*, int, int);
}
extern "C" int fn_802C60C0(char* o, int n)
{
    if (F(int, o, 0x74) == 0 || F(int, o, 0x70) != 0)
        return 0;
    int x0 = F(int, o, 0x58);
    int w = F(int, o, 0x60) - x0;
    int bytes = w * 2;
    int y0 = F(int, o, 0x5c);
    int pitch = F(int, o, 0x80);
    int lim = F(int, o, 0x64) - n;
    int rowb = pitch * n;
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
    if (lim <= F(int, o, 0x5c)) {
        fn_802C5E48(o, 0x20, 7);
    } else {
        while (yy < lim) {
            char* q = p + rowb;
            memcpy(p, q, bytes);
            yy++;
            p = q;
        }
        if (yy < F(int, o, 0x64)) {
            do {
                int nx = yy + 1;
                if (x0 < F(int, o, 0x60)) {
                    do {
                        p[0] = 0x20;
                        x0++;
                        p[1] = 7;
                        p += 2;
                    } while (x0 < F(int, o, 0x60));
                }
                yy = nx;
            } while (yy < F(int, o, 0x64));
        }
    }
    g = lbl_80405914[0];
    if (g)
        g->S2(0, 0, 0x4f, 0x2a);
    return 1;
}
