#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x54];
    virtual void Reset(int);
};
extern "C" void fn_8026A2DC(char* l, V* n) {
    if (n) {
        n->Reset(2);
        F(void*, n, 0x0) = F(void*, l, 0x68);
        F(void*, l, 0x68) = n;
    }
}
