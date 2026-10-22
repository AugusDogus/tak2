#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    virtual void Find_pad0();
    virtual void Find_pad1();
    virtual void Find_pad2();
    virtual void Find_pad3();
    virtual void Find_pad4();
    virtual void Find_pad5();
    virtual void Find_pad6();
    virtual void Find_pad7();
    virtual void Find_pad8();
    virtual void Find_pad9();
    virtual char* Find(void*);
};
extern "C" { extern GP(V) lbl_804055C4; int fn_8003CD38(void*); }
extern "C" int fn_8003D130(void* a) {
    if (!fn_8003CD38(a)) return 0;
    char* x = lbl_804055C4->Find(a);
    bool c = F(int, x, 0x30) == 0 && F(int, x, 0x34) == 1;
    int r = 0;
    if (c) r = 1;
    return r;
}
