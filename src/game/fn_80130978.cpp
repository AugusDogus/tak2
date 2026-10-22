#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA8D4(char*, int, int, char*);
extern "C" void fn_80130978(char* p) { char* q = PORT_F(GP(char), p, 0); int h = PORT_F(S32, q, 0x1e8); if (h) { fn_801CA8D4(lbl_803D5340, h, 0, q); PORT_F(S32, PORT_F(GP(char), p, 0), 0x1e8) = 0; } }
