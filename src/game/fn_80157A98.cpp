#include "port/types.h"
extern "C" F32 lbl_803647BC[];
extern "C" F32 lbl_803647C0[];
extern "C" F32 lbl_803647C4[];
extern "C" void fn_8010F2C8(char*, float, float, float, char*);
extern "C" void fn_80157A98(char* p) { char* q = PORT_F(GP(char), p, 0); fn_8010F2C8(q, lbl_803647BC[0], lbl_803647C0[0], lbl_803647C4[0], q + 0x34); }
