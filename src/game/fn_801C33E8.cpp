#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x4];
    virtual void Call_pad0();
    virtual void Call();
};
extern "C" void CmdCon__Output(char* p) { V* v = F(V*, p, 0x0); if (v) v->Call(); }
