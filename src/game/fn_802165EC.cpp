#include "port/types.h"
extern "C" {
extern char lbl_8037F4F8[];
extern F32 lbl_8037F16C[], lbl_8037F170[], lbl_8037F174[], lbl_8037F178[], lbl_8037F17C[], lbl_8037F180[], lbl_8037F184[];
extern S32 lbl_80405730;
void fn_802D6D08(void* p);
void fn_802D8A88(void* p, float f);
void fn_802D3004(void* p, float a, float b);
}
// Constructor: zeroes the header, takes the next id, sets the float defaults and configures the two members.
extern "C" char* fn_802165EC(char* o)
{
    int z = 0;
    char* m1 = o + 0x30;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    char* m2 = o + 0x21c;
    PORT_F(char*, o, 0xc) = lbl_8037F4F8;
    fn_802D6D08(m1);
    fn_802D6D08(m2);
    int id = lbl_80405730;
    PORT_F(S32, o, 0x10) = id;
    lbl_80405730 = id + 1;
    float k = lbl_8037F16C[0];
    char* v = o + 0x14;
    PORT_F(F32, o, 0x28) = lbl_8037F170[0];
    PORT_F(F32, o, 0x2c) = lbl_8037F174[0];
    PORT_F(F32, o, 0x20) = k;
    PORT_F(F32, o, 0x24) = k;
    PORT_F(F32, o, 0x14) = k;
    fn_802D8A88(m1, lbl_8037F178[0]);
    PORT_F(F32, v, 8) = k;
    PORT_F(F32, v, 4) = k;
    fn_802D3004(m1, lbl_8037F17C[0], lbl_8037F180[0]);
    fn_802D8A88(m2, lbl_8037F178[0]);
    fn_802D3004(m2, lbl_8037F17C[0], lbl_8037F184[0]);
    PORT_F(S32, o, 0x408) = z;
    return o;
}
