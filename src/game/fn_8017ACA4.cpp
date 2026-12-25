#include "port/types.h"
extern "C" char* CameraList_Find(char*, int);
extern "C" void fn_8010329C(char*);
extern "C" void fn_800FC350(char*);
extern "C" void fn_8017ACA4(char* p) { char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4) + 0x70; char* r = CameraList_Find(q, 0xd); PORT_F(S32, r, 0x10) = PORT_F(S32, p, 0); fn_8010329C(r); fn_800FC350(CameraList_Find(q, 0xa)); }
