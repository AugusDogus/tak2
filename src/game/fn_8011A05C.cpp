#include "port/types.h"
extern "C" char gDataPath[];
extern "C" void LoadContext__CopyCurrentPath(char*, char*);
extern "C" void fn_8011A05C(char* p) { LoadContext__CopyCurrentPath(gDataPath, p + 4); char* q = PORT_F(GP(char), p, 0);
PORT_F(S32, p, 8) = 1; PORT_F(S32, p, 0xc) = PORT_F(S32, q, 0x80); PORT_F(S32, p, 0x10) = PORT_F(S32, q, 0xa0); PORT_F(S32, p, 0xd8) = 0;
}
