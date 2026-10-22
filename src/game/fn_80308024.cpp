#include "port/types.h"
extern "C" char* fn_80308024(char* p, int i, int j) { return PORT_F(GP(char), p, 0x90) + (i + j * PORT_F(S32, p, 0x94)) * 0xe0; }
