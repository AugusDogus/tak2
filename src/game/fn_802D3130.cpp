#include "port/types.h"
#include "game/widget.h"
// Widget::SetPos(x, y).
extern "C" void fn_802D3130(Widget* w, float x, float y)
{
    w->SetX(x);
    w->SetY(y);
}
