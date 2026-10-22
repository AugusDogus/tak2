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
extern F32 lbl_8038393C[];
short fn_802B7ED0(void);
short fn_802B7ED8(void);
int fn_802B7A88(int, int, float);
short fn_802B85E0(void);
void* fn_802B7EE4(void);
short fn_802B7F44(void*, int);
}
extern "C" void fn_80283A18(It* it)
{
    int r;
    switch (it->c) {
    case 0xfffd:
        r = fn_802B7ED0();
        goto fix;
    case 0xfffe:
        r = fn_802B7ED8();
        goto fix;
    case 0xfffc:
        r = fn_802B7A88(0, 0, lbl_8038393C[0]);
    fix:
        if (r == 0) r = fn_802B85E0();
        it->e = r;
        it->c = r;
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
