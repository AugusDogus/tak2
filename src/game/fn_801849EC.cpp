#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8035D4D4[], lbl_8035D4F4[], lbl_8035D508[], lbl_8035D524[], lbl_8035D534[], lbl_8035D544[], lbl_8035D560[], lbl_8035D57C[], lbl_8035D5A4[], lbl_8035D5C0[], lbl_8035D5E0[], lbl_8035D600[], lbl_8035D614[], lbl_8035D624[], lbl_8035D644[], lbl_8035D660[], lbl_8035D678[];   // value names
void CTuningSet_BindFloat(char* owner, char* slot, char* name, float a, float b, float c, int id);       // float value: default, min, max
void DataVarInt(char* owner, char* slot, char* name, int a, int b, int c, int id);              // int value: default, min, max
}
// Registers the 17 editable values (15 floats, 2 ints) of an object (s) under their names, in s+0x24..s+0x64.
extern "C" void fn_801849EC(char* s)
{
    CTuningSet_BindFloat(s, s + 0x24, lbl_8035D4D4, 2.0f, 0.0f, 4.0f, -1);
    CTuningSet_BindFloat(s, s + 0x28, lbl_8035D4F4, 5.0f, 0.0f, 40.0f, -1);
    CTuningSet_BindFloat(s, s + 0x2c, lbl_8035D508, 10.0f, 0.0f, 40.0f, -1);
    CTuningSet_BindFloat(s, s + 0x30, lbl_8035D524, 15.0f, 0.0f, 40.0f, -1);
    CTuningSet_BindFloat(s, s + 0x34, lbl_8035D534, 25.0f, 0.0f, 40.0f, -1);
    CTuningSet_BindFloat(s, s + 0x38, lbl_8035D544, 6.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x3c, lbl_8035D560, 3.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x40, lbl_8035D57C, 8.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x44, lbl_8035D5A4, 1.0f, 0.0f, 10.0f, -1);
    CTuningSet_BindFloat(s, s + 0x48, lbl_8035D5C0, 16.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x4c, lbl_8035D5E0, 12.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x50, lbl_8035D600, 10.0f, 0.0f, 40.0f, -1);
    CTuningSet_BindFloat(s, s + 0x54, lbl_8035D614, 2.0f, 0.0f, 5.0f, -1);
    DataVarInt(s, s + 0x58, lbl_8035D624, 0, 0, 100, -1);
    CTuningSet_BindFloat(s, s + 0x5c, lbl_8035D644, 2.0f, 0.0f, 10.0f, -1);
    CTuningSet_BindFloat(s, s + 0x60, lbl_8035D660, 1.25f, 0.75f, 2.0f, -1);
    DataVarInt(s, s + 0x64, lbl_8035D678, 90, 0, 100, -1);
}
