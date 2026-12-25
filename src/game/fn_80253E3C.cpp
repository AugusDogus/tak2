// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_8023DEF8(int, int);
void fn_80246AA8(int, int);
void Cast__AddProtagonist(int arg0, int arg1) {
    fn_8023DEF8(arg0 + 0x14, arg1);
    fn_8023DEF8(arg0 + 0x2C, arg1);
    fn_8023DEF8(arg0 + 0x44, arg1);
    fn_80246AA8(arg0 + 0x80, arg1);
}
}
