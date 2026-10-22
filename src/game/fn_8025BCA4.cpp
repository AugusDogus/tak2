#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x60];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
};
extern "C" int fn_8025BCA4(char* p) { return F(V*, p, 0x180)->v4(); }
