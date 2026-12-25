#include "port/types.h"
#include "game/vtab.h"
extern "C" int Controller__IsAnyButtonReleased(void* e);
struct Pad { VS1(a) virtual void Begin(); virtual void End(); VS7(b) virtual char* Get(int i); };   // slots 1, 2, 10
extern "C" { extern GP(Pad) gInput; }
// Returns whether any of the pad entries passes Controller__IsAnyButtonReleased (bracketed by Begin/End).
extern "C" int fn_80238A84(void)
{
    int r = 0;
    int i = 0;
    gInput->Begin();
    do {
        char* e = gInput->Get(i);
        if (e) {
            if (Controller__IsAnyButtonReleased(e)) r = 1;
        }
    } while (++i <= 0);
    gInput->End();
    return r;
}
