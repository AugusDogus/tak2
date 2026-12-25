#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802612F8=0 PPC_FEWVALS=2
struct Big { char d[0x50c]; };
struct W { char d[0x60];
    virtual ~W();
    virtual int A(int);
    virtual void B();
    virtual int C(int,int);
};
extern "C" {
W* fn_802612F8(void*);
int fn_80190DEC(void*, void*);
}
extern "C" W* fn_80261218(int name, void* path)
{
    W* o = fn_802612F8(new Big);
    if (o == 0) return 0;
    fn_80190DEC((char*)o + 0x20, path);
    if (!o->A(name)) {
        delete o;
        return 0;
    }
    if (!o->C(0x7d00, 1)) {
        o->B();
        delete o;
        return 0;
    }
    return o;
}
