#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned);
extern char lbl_8038B748[];                  // base vtable
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

struct Arr {
    GP(GP(char)) data; S32 count; S32 cap; S32 step; S32 clear;
    GP(char)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(char)& At(int k) { k = Wrap(k); return (*this)[k]; }
};

// Destructor: when the object owns its elements (+8) delete each (virtual dtor at vptr +0, entry 8) through the
// ring-wrapped index of the array at +4, free the array, restore the base vptr and free the object on flag 1.
extern "C" void fn_80307564(char* o, int flags) {
    char* h = o + 4;
    if (F(S32, h, 4)) {
        unsigned n = F(S32, F(GP(char), o, 4), 4);
        for (unsigned i = 0; i < n; i++) {
            char* e = F(GP(Arr), h, 0)->At(i);
            if (e) VFN(void, (char*, int), e, 0, 8)(VTHIS(e, 0, 8), 3);
        }
    }
    char* a = F(GP(char), h, 0);
    if (F(S32, a, 0x10) && F(GP(char), a, 0)) memset(F(GP(char), a, 0), 0, F(S32, a, 8) * 4);
    F(S32, a, 4) = 0;
    a = F(GP(char), h, 0);
    if (a) {
        if (F(GP(char), a, 0)) delete F(GP(char), a, 0);
        delete a;
    }
    F(GP(char), o, 0) = lbl_8038B748;
    if (flags & 1) delete o;
}
