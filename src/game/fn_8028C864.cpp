#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80273AA0=0 PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
extern char lbl_803831D4[];
int fn_80273AA0(int, int, int);
int fn_80274F60(int, const char*, int, int);
void fn_8028CDF8(int, int, int, void*);
}
#define POW2(OFFP, OFFS) { char* g = lbl_803D62B4; char* p = F(char*, g, OFFP); \
    int n = F(int, p, 4); \
    if (n == 0) F(int, g, OFFS) = n; \
    else { F(int, g, OFFS) = 1; if (1 <= F(int, p, 4)) { int s; do { s = F(int, g, OFFS); s += s; F(int, g, OFFS) = s; } while (s <= F(int, p, 4)); } } }
extern "C" int fn_8028C864(int id)
{
    int k = 0;
    char* G = lbl_803D62B4;
    if (F(int, G, 0x480) != 0) {
        do {
            k++;
            if (k > 0x13)
                break;
        } while (F(int, G, 0x480 + k * 4) != 0);
    }
    if (k == 0x14)
        return 0;
    int h = fn_80273AA0(id, 0, 0);
    if (!h)
        return 0;
    for (int j = 0; j < 0x14; j++)
        if (F(int, lbl_803D62B4, 0x480 + j * 4) == h)
            return h;
    G = lbl_803D62B4;
    int off = k * 4;
    F(int, G, 0x480 + off) = h;
    F(int, G, 0x4d0 + off) = fn_80274F60(0x82, lbl_803831D4, h, 0);
    F(int, G, 0x2a0 + off) = fn_80274F60(0x66, lbl_803831D4, h, 0);
    F(int, G, 0x340 + off) = fn_80274F60(0x64, lbl_803831D4, h, 0);
    F(int, G, 0x2f0 + off) = fn_80274F60(0x65, lbl_803831D4, h, 0);
    F(int, G, 0x390 + off) = fn_80274F60(0x6a, lbl_803831D4, h, 0);
    F(int, G, 0x3e0 + off) = fn_80274F60(0x6c, lbl_803831D4, h, 0);
    fn_8028CDF8(h, k, 0x88, F(void*, G, 0x540));
    fn_8028CDF8(h, k, 0x85, F(void*, G, 0x544));
    fn_8028CDF8(h, k, 0x84, F(void*, G, 0x548));
    fn_8028CDF8(h, k, 0x8a, F(void*, G, 0x54c));
    fn_8028CDF8(h, k, 0x8b, F(void*, G, 0x550));
    POW2(0x540, 0x554)
    POW2(0x544, 0x558)
    POW2(0x548, 0x55c)
    POW2(0x54c, 0x560)
    POW2(0x550, 0x564)
    return h;
}
