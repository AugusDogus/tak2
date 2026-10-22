#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8035AD74[], lbl_8035AD80[], lbl_8035AD8C[], lbl_8035AD94[], lbl_8035ADA0[];   // value names
void fn_801CDC3C(char* owner, char* slot, char* name, int id, float a, float b, float c);       // float value: default, min, max
void fn_801CDCD0(char* owner, char* slot, char* name, int a, int id);                              // flag value
void fn_801CDD8C(char* owner, char* slot, char* name, int id, float x, float y, float z, float x0, float y0, float z0, float x1, float y1, float z1);   // vector value
}
// Registers the five editable values of an object (s) under their names: a flag, a vector and three floats.
extern "C" void fn_801848C4(char* s)
{
    fn_801CDCD0(s, s + 0x24, lbl_8035AD80, 0, -1);
    fn_801CDD8C(s, s + 0x28, lbl_8035AD8C, -1, 0.0f, 0.0f, 0.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f);
    fn_801CDC3C(s, s + 0x34, lbl_8035AD94, -1, 2.0f, 0.0f, 20.0f);
    fn_801CDC3C(s, s + 0x38, lbl_8035AD74, -1, 10.0f, 0.0f, 50.0f);
    fn_801CDC3C(s, s + 0x3c, lbl_8035ADA0, -1, 0.5f, 0.0f, 10.0f);
}
