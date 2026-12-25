#include "port/types.h"
#include "game/vtab.h"
struct O {
    char d[0x8];
    VS5(f0)
    virtual void s5(int r);
};
extern "C" {
extern char lbl_80385100[];
int CMenuItem_Printf(char* f, ...);
}
extern "C" void EzString__AssignInt(O* o)
{
    o->s5(CMenuItem_Printf(lbl_80385100));
}
