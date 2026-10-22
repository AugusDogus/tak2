// ppcdiff-plain: off random words are taken as child offsets and record counts (endless recursion / loops); steered trees below (offsets are stored little-endian, the function swaps them)
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000010=0x00020000,0x81000014=0,0x81000018=0,0x8100001c=0,0x81000020=0x00010000,0x81000024=0x02000000,0x81000210=0,0x81000214=0,0x81000218=0,0x8100021c=0,0x81000220=0,0x81000224=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000010=0,0x81000014=0x00020000,0x81000018=0x00030000,0x8100001c=0x00040000,0x81000020=0,0x81000024=0,0x81000210=0,0x81000214=0,0x81000218=0,0x8100021c=0,0x81000220=0,0x81000224=0,0x81000310=0,0x81000314=0,0x81000318=0,0x8100031c=0,0x81000320=0,0x81000324=0,0x81000410=0,0x81000414=0,0x81000418=0,0x8100041c=0,0x81000420=0x00010000,0x81000424=0x01000000 PPC_CMPVALS=1
#include "port/types.h"
// ppcdiff-plain: off random words are taken as child offsets and record counts (endless recursion / loops); steered trees below (offsets are stored little-endian, the function swaps them)
#define F(T, p, off) PORT_F(T, p, off)
extern "C" void fn_80231084(void*);
static inline void Swap(void* p)
{
    unsigned char* b = (unsigned char*)p;
    unsigned char t0 = b[0], t1 = b[1];
    b[0] = b[3];
    b[1] = b[2];
    b[2] = t1;
    b[3] = t0;
}
extern "C" void fn_80230E14(char* o)
{
    Swap(o);
    Swap(o + 4);
    Swap(o + 8);
    Swap(o + 12);
    for (int i = 0; i < 4; i++)
        Swap(o + 0x10 + i * 4);
    Swap(o + 0x20);
    Swap(o + 0x24);
    int off = F(S32, o, 0x20);
    if (off) {
        F(GP(char), o, 0x20) = o + off;
        for (unsigned i = 0; i < F(U32, o, 0x24); i++)
            fn_80231084(F(GP(char), o, 0x20) + i * 0x5c);
    }
    if (F(S32, o, 0x10)) {
        F(GP(char), o, 0x10) = o + F(S32, o, 0x10);
        fn_80230E14(F(GP(char), o, 0x10));
    }
    if (F(S32, o, 0x14)) {
        F(GP(char), o, 0x14) = o + F(S32, o, 0x14);
        fn_80230E14(F(GP(char), o, 0x14));
    }
    if (F(S32, o, 0x18)) {
        F(GP(char), o, 0x18) = o + F(S32, o, 0x18);
        fn_80230E14(F(GP(char), o, 0x18));
    }
    if (F(S32, o, 0x1c)) {
        F(GP(char), o, 0x1c) = o + F(S32, o, 0x1c);
        fn_80230E14(F(GP(char), o, 0x1c));
    }
}
