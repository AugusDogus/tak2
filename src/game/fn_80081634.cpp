#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80294BF0(char*);
void fn_8029B3C8(char*, int);
void fn_80275DF0(char*);
}
// Destructor: release the effect, detach the model if attached, destroy the member, free when asked.
extern "C" void fn_80081634(char* o, int flags)
{
    if (F(char*, o, 0xc4)) fn_80294BF0(F(char*, o, 0xc4));
    if (F(unsigned, o, 0xd0) & 4) {
        fn_8029B3C8(o + 0xd4, 0);
        F(unsigned, o, 0xd0) &= ~4;
    }
    fn_80275DF0(o + 0xd4);
    if (flags & 1) delete o;
}
