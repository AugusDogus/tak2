#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Elem { char d[0x18]; ~Elem() {} };
struct Arr { Elem e[2]; };
extern "C" {
extern char lbl_8036E070[];
void fn_80084B78(char*, int);
}
// Destructor body: vtable at +0x50, the member array at +0x58, then the base.
extern "C" void fn_80074CB4(char* o, int pa4)
{
    F(char*, o, 0x50) = lbl_8036E070;
    ((Arr*)(o + 0x58))->~Arr();
    fn_80084B78(o, pa4);
}
