// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x60]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS3(f) virtual void Release(int e); };   // vptr at +0x60, slot 43
// Releases every stored entry (+0x10..) through the virtual and clears the count; returns 1.
extern "C" int fn_8025F50C(char* o)
{
    int i = 0;
    if (i < PORT_F(S32, o, 0xc)) {
        int off = 0;
        char* p = o + 0x10;
        do {
            i++;
            ((Ob*)o)->Release(PORT_F(S32, p, 0));
            PORT_F(S32, p, 0) = 0;
            p += 4;
        } while (i < PORT_F(S32, o, 0xc));
    }
    PORT_F(S32, o, 0xc) = 0;
    return 1;
}
