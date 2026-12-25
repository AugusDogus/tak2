#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; };
extern "C" {
extern char DebugMenu__vtable[];
extern GP(O) lbl_80405930;
void GameMenu__dtor(O* o, int);
}
extern "C" void DebugMenu__dtor(O* o, int pa4)
{
    O* g = lbl_80405930;
    o->vt = DebugMenu__vtable;
    if (g == o) lbl_80405930 = 0;
    GameMenu__dtor(o, pa4);
}
