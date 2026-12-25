#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8035AD74[], lbl_8035AD80[], lbl_8035AD8C[], lbl_8035AD94[], lbl_8035ADA0[];   // value names
void CTuningSet_BindFloat(char* owner, char* slot, char* name, float a, float b, float c, int id);       // float value: default, min, max
void DataVarBool(char* owner, char* slot, char* name, int a, int id);                              // flag value
void TuningTable__AddVector(char* owner, char* slot, char* name, float x, float y, float z, float x0, float y0, float z0, float x1, float y1, float z1, int id);   // vector value
}
// Registers the five editable values of an object (s) under their names: a flag, a vector and three floats.
extern "C" void fn_801848C4(char* s)
{
    DataVarBool(s, s + 0x24, lbl_8035AD80, 0, -1);
    TuningTable__AddVector(s, s + 0x28, lbl_8035AD8C, 0.0f, 0.0f, 0.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, -1);
    CTuningSet_BindFloat(s, s + 0x34, lbl_8035AD94, 2.0f, 0.0f, 20.0f, -1);
    CTuningSet_BindFloat(s, s + 0x38, lbl_8035AD74, 10.0f, 0.0f, 50.0f, -1);
    CTuningSet_BindFloat(s, s + 0x3c, lbl_8035ADA0, 0.5f, 0.0f, 10.0f, -1);
}
