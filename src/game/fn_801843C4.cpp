#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80354CC8[], lbl_80354CD4[], lbl_80354CE0[], lbl_80354CF0[], lbl_80354CFC[], lbl_80354D04[], lbl_80354D10[];   // value names
void CTuningSet_BindFloat(char* owner, char* slot, char* name, float a, float b, float c, int id);       // float value: default, min, max
}
// Registers the seven editable values of an object (s) under their names.
extern "C" void fn_801843C4(char* s)
{
    CTuningSet_BindFloat(s, s + 0x24, lbl_80354CC8, 0.49000000953674316f, 0.0f, 1.0f, -1);
    CTuningSet_BindFloat(s, s + 0x28, lbl_80354CD4, 0.0f, -1.0f, 1.0f, -1);
    CTuningSet_BindFloat(s, s + 0x2c, lbl_80354CE0, 0.5f, 0.0f, 1.0f, -1);
    CTuningSet_BindFloat(s, s + 0x30, lbl_80354CF0, -9.800000190734863f, 0.0f, -19.600000381469727f, -1);
    CTuningSet_BindFloat(s, s + 0x34, lbl_80354CFC, 1.0f, 0.0f, 1.0f, -1);
    CTuningSet_BindFloat(s, s + 0x38, lbl_80354D04, 40.0f, 0.0f, 100.0f, -1);
    CTuningSet_BindFloat(s, s + 0x3c, lbl_80354D10, 2.0f, 0.0f, 10.0f, -1);
}
