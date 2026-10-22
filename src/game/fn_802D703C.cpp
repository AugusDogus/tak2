#include "port/types.h"
#include "game/widget.h"
extern "C" char lbl_80385240[];          // ""
// Clear the text.
extern "C" void fn_802D703C(Widget* w)
{
    w->SetText(lbl_80385240);
}
