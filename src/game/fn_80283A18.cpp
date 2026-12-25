#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xfffd,0x92000008=0x00050000 PPC_RET=fn_802B7ED0=0,fn_802B7ED8=0,fn_802B7A88=0,fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xfffd,0x92000008=0x00050000 PPC_RET=fn_802B7ED0=1,fn_802B7ED8=1,fn_802B7A88=1,fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xfffe,0x92000008=0x00050000 PPC_RET=fn_802B7ED0=0,fn_802B7ED8=0,fn_802B7A88=0,fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xfffe,0x92000008=0x00050000 PPC_RET=fn_802B7ED0=1,fn_802B7ED8=1,fn_802B7A88=1,fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xfffc,0x92000008=0x00050000 PPC_RET=fn_802B7ED0=0,fn_802B7ED8=0,fn_802B7A88=0,fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xfffc,0x92000008=0x00050000 PPC_RET=fn_802B7ED0=1,fn_802B7ED8=1,fn_802B7A88=1,fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0xffff,0x92000008=0x00050000 PPC_RET=fn_802B85E0=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x0012,0x92000008=0x00050000
struct It { char pad[6]; U16 c; U16 e; };
extern "C" {
int fn_802B7ED0(void);
int fn_802B7ED8(void);
short fn_802B7A88(int, int, float);
int fn_802B85E0(void);
void* fn_802B7EE4(void);
int fn_802B7F44(void*, int);
}
extern "C" void fn_80283A18(It* it)
{
    S16 r;
    switch (it->c) {
    case 0xfffe:
        r = fn_802B7ED8();
        if (r == 0) r = fn_802B85E0();
        it->c = r; it->e = r;
        break;
    case 0xfffd:
        r = fn_802B7ED0();
        if (r == 0) r = fn_802B85E0();
        it->c = r; it->e = r;
        break;
    case 0xfffc:
        r = fn_802B7A88(0, 0, 1.0f);
        if (r == 0) r = fn_802B85E0();
        it->c = r; it->e = r;
        break;
    case 0xffff:
        it->c = fn_802B85E0();
        it->e = fn_802B85E0();
        break;
    default:
        it->c = fn_802B7F44(fn_802B7EE4(), it->c);
        it->e = fn_802B7F44(fn_802B7EE4(), it->e);
        break;
    }
}
