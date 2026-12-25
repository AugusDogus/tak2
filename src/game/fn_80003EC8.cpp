#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/pool.h"
extern "C" { extern char lbl_80344E50[], lbl_80344EA0[]; void Heap_Delete(void*); }

// Result node destructor: delete every hit in the list at +0x14 that is owned (+0x30).
extern "C" void fn_80003EC8(char* self, int flags) {
    F(void*, self, 0x10) = lbl_80344E50;
    while (F(char*, self, 0x14)) {
        char* h = F(char*, self, 0x14);
        if (F(int, h, 0x30)) {
            F(char*, self, 0x14) = F(char*, h, 0x28);
            if (h) PoolDelete(h);
        } else {
            F(char*, self, 0x14) = F(char*, h, 0x28);
        }
    }
    F(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) Heap_Delete(self);
}
