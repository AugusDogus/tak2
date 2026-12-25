// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern char lbl_80381D78[];
}
// Clears the record.
extern "C" int AmbientTrack__Reset(void *arg0) {
    float f = *(F32*)lbl_80381D78;
    PORT_F(S8, arg0, 0) = (signed char)0;
    PORT_F(S32, arg0, 0x20) = 0;
    PORT_F(F32, arg0, 0x24) = f;
    PORT_F(S32, arg0, 0x2C) = 0;
    PORT_F(F32, arg0, 0x34) = f;
    PORT_F(S32, arg0, 0x28) = 0;
    PORT_F(F32, arg0, 0x30) = f;
}
