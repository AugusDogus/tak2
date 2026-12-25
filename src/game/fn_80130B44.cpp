// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" void fn_80086FA8(int, char*);
extern "C" int fn_8011B9B8(char*, int, int, float);
extern "C" void fn_80130B44(char* p) { char* q = PORT_F(GP(char), p, 0); int v = PORT_F(S32, q, 0x228); PORT_F(S32, q, 0x228) = 0; if (v) return; char* r = PORT_F(GP(char), p, 0); fn_80086FA8(PORT_F(S32, r, 0x64dc), r); char* s = PORT_F(GP(char), p, 0); fn_8011B9B8(PORT_F(GP(char), s, 0x5bf8), PORT_F(S32, PORT_F(GP(char), s, 0x64dc), 0x4f0), 0, 1.0f); PORT_F(S32, PORT_F(GP(char), p, 0), 0x228) = 1; }
