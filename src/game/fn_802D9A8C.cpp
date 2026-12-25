#include "port/types.h"
extern "C" {
extern char lbl_803885E8[];
void CMenuItem_AddChild(void*, void*);
void fn_802D9E84(void*, float, float, const char*);
void fn_802D348C(void*, float);
}
inline void* operator new(unsigned, void* p) { return p; }
struct Label { char d[0x198]; GP(char) vt; Label() asm("CMenuItem_ctor"); };
struct Text { char d[0x1ec]; Text() asm("CTextItem_ctor"); };
struct PanelBase : Label { PanelBase() { vt = lbl_803885E8; } };
struct Panel : PanelBase {
    Label back;
    Label front;
    Label left[5];
    Label top;
    Label right[5];
    Label mid;
    Label upper[5];
    Label bottom;
    Label lower[5];
    Label cap;
    Text text;
    char p2d60[8];
    F32 sx, sy;
    Panel()
    {
        CMenuItem_AddChild(this, &back);
        CMenuItem_AddChild(this, &front);
        CMenuItem_AddChild(this, &top);
        CMenuItem_AddChild(this, &mid);
        CMenuItem_AddChild(this, &bottom);
        for (int i = 0; i < 5; i++) {
            CMenuItem_AddChild(this, &left[i]);
            CMenuItem_AddChild(this, &right[i]);
            CMenuItem_AddChild(this, &upper[i]);
            CMenuItem_AddChild(this, &lower[i]);
        }
        CMenuItem_AddChild(this, &text);
        fn_802D9E84(this, 0.5f, 0.0f, "");
        fn_802D348C(&back, 0.7f);
        fn_802D348C(&cap, 0.65f);
        sx = 0.0f;
        sy = 0.0f;
    }
};
extern "C" void* fn_802D9A8C(Panel* o)
{
    new (o) Panel;
    return o;
}
