// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
unsigned short fn_802B874C(int, int);
unsigned short fn_802B871C(void);
unsigned short fn_802B8728(void);
struct TexBind { GP(void) image; char pad[0xa8 - 4]; };
struct BindBlock { U16 first; char pad[2]; GP(TexBind) binds; };
BindBlock* TexBind__FindBlock(void*, int);
extern GP(void) gGfxState244;
}
static inline TexBind* Get(BindBlock* b, int id)
{
    if (b->binds == 0) return 0;
    return b->binds + (id - b->first);
}
static inline TexBind* Find(void* mgr, int id)
{
    BindBlock* b = TexBind__FindBlock(mgr, id);
    if (b == 0) return 0;
    return Get(b, id);
}
extern "C" void* TexBind__GetImageData(int id, int arg)
{
    void* mgr = gGfxState244;
    if (fn_802B874C(id, arg) != 0) {
        fn_802B871C();
        if (id == fn_802B8728())
            id = fn_802B871C();
    }
    return Find(mgr, id)->image;
}
