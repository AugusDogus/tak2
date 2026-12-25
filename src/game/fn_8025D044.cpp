#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x60];
    virtual void Get_pad0();
    virtual void Get_pad1();
    virtual void Get_pad2();
    virtual void Get_pad3();
    virtual void Get_pad4();
    virtual void Get_pad5();
    virtual void Get_pad6();
    virtual int Get();
};
extern "C" int Audio__GetMaxChannels(char* p) {
    V* v = F(V*, p, 0x180);
    int r;
    if (v) r = v->Get();
    else r = 0;
    return r;
}
