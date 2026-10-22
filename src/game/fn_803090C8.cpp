#include "port/types.h"
extern "C" S16* fn_803090C8(char* p, int i, int j) { return PORT_F(GP(S16), p, 4) + (i * PORT_F(S32, p, 0xc) + j); }
