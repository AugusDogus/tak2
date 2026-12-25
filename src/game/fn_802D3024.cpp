#include "port/types.h"
// Widget (vptr +0x198).
struct Widget2 {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void SetPos(float, float);   // +0xa0
};
extern "C" {
float GetScreenWidthF(void);                 // screen width scale
float GetScreenHeightF(void);                 // screen height scale
}
// Widget::SetPos in screen units.
extern "C" void fn_802D3024(Widget2* w, float x, float y)
{
    w->SetPos(x * GetScreenWidthF(), y * GetScreenHeightF());
}
