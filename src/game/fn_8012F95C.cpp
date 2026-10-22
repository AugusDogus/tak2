#include "port/types.h"
extern "C" int fn_8023BD8C(char*, int);
extern "C" int fn_8012F95C(char* p) { int b = PORT_F(U8, PORT_F(GP(char), p, 0), 0x6324); if (b != 0xff && fn_8023BD8C(PORT_F(GP(char), p, 0), b)) return 1; b = PORT_F(U8, PORT_F(GP(char), p, 0), 0x6325); if (b != 0xff && fn_8023BD8C(PORT_F(GP(char), p, 0), b)) return 1; b = PORT_F(U8, PORT_F(GP(char), p, 0), 0x632a); if (b != 0xff && fn_8023BD8C(PORT_F(GP(char), p, 0), b)) return 1; return 0; }
