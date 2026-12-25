#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x198];
    virtual void Stop(int);
};
extern "C" { extern char lbl_8036A220[]; extern char lbl_8036A328[]; void Heap_Delete(void*); }
extern "C" void fn_800EFBA0(char* self, int flags) {
    F(void*, self, 0xc) = lbl_8036A220;
    if (F(V*, self, 0x10)) F(V*, self, 0x10)->Stop(3);
    F(void*, self, 0xc) = lbl_8036A328;
    if (flags & 1) Heap_Delete(self);
}
