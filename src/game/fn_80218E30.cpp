#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0xc];
    virtual void Call_pad0();
    virtual void Call();
};
extern "C" void fn_80218E30(char* p) { V* v = F(V*, p, 0x10); if (v) v->Call(); }
