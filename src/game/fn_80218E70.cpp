#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0xc];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
};
extern "C" int fn_80218E70(char* p) {
    V* v = F(V*, p, 0x10);
    int r;
    if (v) r = v->v4();
    else r = 0;
    return r;
}
