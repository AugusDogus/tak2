#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BAC74(void*);   // free
}
struct Elem { ~Elem() {} };

// Destructor: release the element buffer (trivial element destructors), delete if flagged.
extern "C" void fn_80033B54(char* p, int flags) {
    Elem* buf = F(Elem*, p, 0x214);
    if (buf) {
        int n = F(int, p, 0x218);
        for (int i = 0; i < n; i++) buf[i].~Elem();
        fn_801BAC74(buf);
        F(Elem*, p, 0x214) = 0;
    }
    if (flags & 1) delete p;
}
