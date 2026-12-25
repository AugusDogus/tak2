#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_801C0D14(int);
void SfxLoop_Stop(S32*);
void fn_801C0ED8(S32*);
}
// Stop (if playing) and release the object's sound handle.
extern "C" void fn_8007F834(char* o)
{
    if (F(int, o, 0x464)) {
        if (fn_801C0D14(F(int, o, 0x464))) SfxLoop_Stop(&F(int, o, 0x464));
        fn_801C0ED8(&F(int, o, 0x464));
        F(int, o, 0x464) = 0;
    }
}
