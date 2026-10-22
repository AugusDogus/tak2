#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_801AAE60(void* e);
struct Pad { VS1(a) virtual void Begin(); virtual void End(); VS7(b) virtual char* Get(int i); };   // slots 1, 2, 10
extern "C" { extern GP(Pad) lbl_804055C4; }
// Returns whether any of the pad entries passes fn_801AAE60 (bracketed by Begin/End).
extern "C" int fn_802389AC(void)
{
    int r = 0;
    int i = 0;
    lbl_804055C4->Begin();
    do {
        char* e = lbl_804055C4->Get(i);
        if (e) {
            if (fn_801AAE60(e)) r = 1;
        }
    } while (++i <= 0);
    lbl_804055C4->End();
    return r;
}
