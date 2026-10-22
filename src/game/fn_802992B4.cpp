// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct G { char a[0x10]; S32 p10; S32 p14; char b[8]; S32 p20; S32 p24; char c[0xf0]; S32 pb14; };
struct Col { U8 r, g, b, a; };
extern "C" {
extern S32 lbl_803D6C3C[];
extern GP(G) lbl_804058E4;
extern F32 lbl_80383D2C[], lbl_80383D30[], lbl_80383D34[];
void fn_802B23A0(int a);
void fn_802BA2C4(int a);
void fn_802B96B4(void);
void fn_802B9BC8(float a, float b, float c);
void fn_802B9B44(float a, float b, float c);
void fn_80323820(void* p, int a);
void fn_802BD6CC(int a, int b, Col* c);
}
extern "C" void fn_802992B4(int on)
{
    lbl_803D6C3C[0] = 1;
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802B96B4();
    if (on) {
        fn_802B9BC8(lbl_80383D2C[0], lbl_80383D2C[0], lbl_80383D30[0]);
        fn_802B9B44(lbl_80383D2C[0], lbl_80383D2C[0], lbl_80383D34[0]);
    }
    G* g = lbl_804058E4;
    char* p = (char*)g->p14;
    if (g->p20 == 0 && g->p10 != (int)PORT_ADDR(p)) {   // guest address (a host pointer does not fit an int)
        fn_80323820(p, *(S32*)(p + 0xb14));
        g->p10 = (int)PORT_ADDR(p);
    }
    int one = 1;
    lbl_804058E4->p20 = one;
    Col c;
    c.r = -1;
    c.a = 0xff;
    c.g = 0xff;
    c.b = 0xff;
    fn_802BD6CC(0, 0, &c);
    lbl_804058E4->p24 = one;
}
