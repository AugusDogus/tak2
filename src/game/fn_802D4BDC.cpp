#include "port/types.h"
#include "game/widget.h"
// Widget::SetRect(x0, y0, x1, y1): corners clockwise from (x0, y0).
extern "C" void fn_802D4BDC(Widget* w, float x0, float y0, float x1, float y1)
{
    w->SetCorners(x0, y0, x1, y0, x1, y1, x0, y1);
}
