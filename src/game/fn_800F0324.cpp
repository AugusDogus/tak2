#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x198];
    virtual void Stop(int);
};
extern "C" { extern char lbl_8036A1B8[]; extern char lbl_8036A328[]; void fn_801BB9E0(void*); }
extern "C" void fn_800F0324(char* self, int flags) {
    F(void*, self, 0xc) = lbl_8036A1B8;
    if (F(V*, self, 0x10)) F(V*, self, 0x10)->Stop(3);
    F(void*, self, 0xc) = lbl_8036A328;
    if (flags & 1) fn_801BB9E0(self);
}
