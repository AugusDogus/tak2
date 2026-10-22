#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    virtual void Visit_pad0();
    virtual void Visit(int, int, void*);
};
extern "C" int fn_8017F0C0(V* self, char* x) {
    if (F(int, x, 0xc)) {
        for (int i = 0; i < F(int, self, 0xc); i++) self->Visit(F(int, x, 0x4), i, x + 0x10);
    } else {
        for (int i = 0; i < F(int, self, 0x8); i++) self->Visit(i, F(int, x, 0x8), x + 0x10);
    }
    return 1;
}
