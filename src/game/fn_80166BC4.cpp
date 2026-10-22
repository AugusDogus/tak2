#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x4];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern "C" void fn_80166BC4(char* p) { F(V*, p, 0x130)->v3(); }
