#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Mg { virtual int S0(void*); };
struct Vb { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS2(h) virtual void S50(); };   // entry 50 (+0x198)
extern "C" {
extern GP(Mg) lbl_804056B0[];
extern S32 lbl_80405778;
extern F32 lbl_803D5278[];
extern const F32 lbl_8037DCA0[];
extern const F32 lbl_8037DCA4[];
extern const F32 lbl_8037DCA8[];
void fn_8020B34C(void*);
void fn_80253EE0(int, void*);
void fn_80253F04(int, void*);
void fn_802A5A0C(void*, int, unsigned);
}
extern "C" void fn_8020973C(Vb* o)
{
    Mg* g = lbl_804056B0[0];
    int n = g->S0((char*)o + 0x34);
    F(int, o, 0x3ec) = n;
    int r = 0;
    if (F(int, o, 0x248) != 0 || !(n > F(int, o, 0x3f0)) || F(float, o, 0x114) > lbl_8037DCA0[0])
        r = 1;
    if (F(int, o, 0x24c) == 0) {
        F(int, o, 0x250) = r;
        fn_8020B34C(o);
    }
    if (F(int, o, 0x250) == 0 && F(int, o, 0x24c) == 0)
        o->S50();
    if (F(int, o, 0x258) == 0) {
        int a = F(int, o, 0x254);
        int b = F(int, o, 0x250);
        if (a != b) {
            if (b) {
                fn_80253EE0(lbl_80405778, o);
                F(int, o, 0x254) = 1;
            } else {
                fn_80253F04(lbl_80405778, o);
                F(int, o, 0x254) = b;
            }
        }
    }
    if (F(int, o, 0x250)) {
        char* sb = F(char*, o, 0x80);
        if (F(int, sb, 0xfc)) {
            float v = lbl_803D5278[0] * lbl_8037DCA4[0] + lbl_8037DCA8[0];
            fn_802A5A0C(sb, 3, (unsigned short)(int)v);
        }
        F(int, o, 0x260) = 0;
    }
}
