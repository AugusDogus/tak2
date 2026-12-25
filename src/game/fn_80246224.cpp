// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_8023E4B0(int, int, int);
extern char lbl_80381240[];
typedef struct { S32 a, b, c, d; } Q4;
}
// Constructor: base init, table pointer, cleared fields and two zero records (+0x1c, +0x54).
extern "C" int Attachment__Construct(char *arg0, int arg1, int arg2) {
    fn_8023E4B0((int) arg0, arg1, arg2);
    PORT_F(S32, arg0, 0x48) = 0;
    PORT_F(GP(char), arg0, 0x18) = lbl_80381240;
    PORT_F(S32, arg0, 0x44) = 0;
    PORT_F(S32, arg0, 0x40) = 0;
    PORT_F(S32, arg0, 0x4C) = 0;
    PORT_F(S32, arg0, 0x50) = 0;
    PORT_F(S32, arg0, 0x1C) = 0;
    PORT_F(S32, arg0, 0x20) = 0;
    PORT_F(S32, arg0, 0x24) = 0;
    PORT_F(S32, arg0, 0x28) = 0;
    *(Q4*)(arg0 + 0x54) = *(Q4*)(arg0 + 0x1C);
    return (int) arg0;
}
