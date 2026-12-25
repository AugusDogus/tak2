#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
struct Obj { char pad[0x18]; VS1(a) virtual void Changed(int, int, int); };
extern "C" {
extern char lbl_8035AD00[], lbl_8035AD0C[], lbl_8035AD20[], lbl_8035AD30[], lbl_8035AD3C[], lbl_8035AD50[], lbl_8035AD64[], lbl_8035AD74[];   // value names
void CTuningSet_BindFloat(char* owner, char* slot, char* name, float a, float b, float c, int id);       // float value: default, min, max
}
// Registers the eight editable values of an object (s) under their names, then tells it that its values changed
// (virtual slot 1 at vptr +0x18).
extern "C" void fn_80184728(char* s)
{
    CTuningSet_BindFloat(s, s + 0x24, lbl_8035AD00, 0.0f, 0.0f, 100.0f, -1);
    CTuningSet_BindFloat(s, s + 0x28, lbl_8035AD0C, 70.0f, 0.0f, 500.0f, -1);
    CTuningSet_BindFloat(s, s + 0x2c, lbl_8035AD20, -0.25f, -1.0f, 0.0f, -1);
    CTuningSet_BindFloat(s, s + 0x30, lbl_8035AD30, 1.4299999475479126f, 0.0f, 4.0f, 0);
    CTuningSet_BindFloat(s, s + 0x38, lbl_8035AD3C, 0.699999988079071f, 0.0f, 5.0f, 0);
    CTuningSet_BindFloat(s, s + 0x40, lbl_8035AD50, 0.699999988079071f, 0.0f, 5.0f, 0);
    CTuningSet_BindFloat(s, s + 0x48, lbl_8035AD64, 15.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x4c, lbl_8035AD74, 10.579999923706055f, 0.0f, 20.0f, -1);
    ((Obj*)s)->Changed(0, 0, 0);
}
