#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x18];
    virtual void Reset(int);
};
extern "C" void fn_8025A2C4(char* l, V* n) {
    if (n) {
        n->Reset(2);
        F(void*, n, 0x0) = F(void*, l, 0x4);
        F(void*, l, 0x4) = n;
    }
}
