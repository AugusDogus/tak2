#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
struct Obj { char pad[0x18]; VS1(a) virtual void Changed(int, int, int); };
extern "C" {
extern char lbl_8035AD00[], lbl_8035AD0C[], lbl_8035AD20[], lbl_8035AD30[], lbl_8035AD3C[], lbl_8035AD50[], lbl_8035AD64[], lbl_8035AD74[];   // value names
void fn_801CDC3C(char* owner, char* slot, char* name, int id, float a, float b, float c);       // float value: default, min, max
}
// Registers the eight editable values of an object (s) under their names, then tells it that its values changed
// (virtual slot 1 at vptr +0x18).
extern "C" void fn_80184728(char* s)
{
    fn_801CDC3C(s, s + 0x24, lbl_8035AD00, -1, 0.0f, 0.0f, 100.0f);
    fn_801CDC3C(s, s + 0x28, lbl_8035AD0C, -1, 70.0f, 0.0f, 500.0f);
    fn_801CDC3C(s, s + 0x2c, lbl_8035AD20, -1, -0.25f, -1.0f, 0.0f);
    fn_801CDC3C(s, s + 0x30, lbl_8035AD30, 0, 1.4299999475479126f, 0.0f, 4.0f);
    fn_801CDC3C(s, s + 0x38, lbl_8035AD3C, 0, 0.699999988079071f, 0.0f, 5.0f);
    fn_801CDC3C(s, s + 0x40, lbl_8035AD50, 0, 0.699999988079071f, 0.0f, 5.0f);
    fn_801CDC3C(s, s + 0x48, lbl_8035AD64, -1, 15.0f, 0.0f, 20.0f);
    fn_801CDC3C(s, s + 0x4c, lbl_8035AD74, -1, 10.579999923706055f, 0.0f, 20.0f);
    ((Obj*)s)->Changed(0, 0, 0);
}
