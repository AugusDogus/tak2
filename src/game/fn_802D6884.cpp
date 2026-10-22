#include "port/types.h"
#include "game/vtab.h"
struct O {
    char d[0x8];
    VS5(f0)
    virtual void s5(int r);
};
extern "C" {
extern char lbl_80385400[];
int fn_802D6284(char* f, ...);
}
extern "C" void fn_802D6884(O* o, double x)
{
    o->s5(fn_802D6284(lbl_80385400, x));
}
