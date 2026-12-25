// ppcdiff-run: PPC_RET=fn_802C15D8=0
// ppcdiff-run: PPC_ARGS=a1=5 PPC_RET=fn_802B874C=1,fn_802B8728=5,fn_802B871C=6,fn_802C15D8=0x81000000 PPC_POKE=0x81000000=0x00010000,0x81000004=0x82000000
// ppcdiff-run: PPC_ARGS=a1=5 PPC_RET=fn_802B874C=1,fn_802B8728=4,fn_802C15D8=0x81000000 PPC_POKE=0x81000000=0x00010000,0x81000004=0
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
unsigned short fn_802B874C(int, int);
unsigned short fn_802B871C(void);
unsigned short fn_802B8728(void);
struct TexBind { GP(void) image; char pad[0xa8 - 4]; };
struct BindBlock { U16 first; char pad[2]; GP(TexBind) binds; };
BindBlock* fn_802C15D8(void*, int);
extern GP(void) lbl_804058EC;
}
static inline TexBind* Get(BindBlock* b, int id)
{
    if (b->binds == 0) return 0;
    return b->binds + (id - b->first);
}
static inline TexBind* Find(void* mgr, int id)
{
    BindBlock* b = fn_802C15D8(mgr, id);
    if (b == 0) return 0;
    return Get(b, id);
}
extern "C" void* fn_802BFD14(int id, int arg)
{
    void* mgr = lbl_804058EC;
    if (fn_802B874C(id, arg) != 0) {
        fn_802B871C();
        if (id == fn_802B8728())
            id = fn_802B871C();
    }
    return Find(mgr, id)->image;
}
