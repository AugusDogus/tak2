#include "port/types.h"
struct Q { S32 d; virtual int Lookup(int i); };   // vptr at +4, slot 0
extern "C" { extern Q* lbl_80405780; }
// Looks up the entry for the id at +0x52c when active, else 0.
extern "C" int fn_801F8C04(char* o)
{
    int r;
    if (PORT_F(S32, o, 0x500)) r = lbl_80405780->Lookup(PORT_F(S32, o, 0x52c));
    else r = 0;
    return r;
}
