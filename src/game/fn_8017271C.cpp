#include "port/types.h"
extern "C" GP(char) lbl_8040513C;
extern "C" char* fn_80149DD0(char*, int, int);
extern "C" int fn_80172760(char*, char*);
extern "C" int fn_8017271C(char* p, char* q) { return fn_80172760(p, fn_80149DD0(lbl_8040513C, PORT_F(S32, p, 0x958), PORT_F(U8, q, 0x22))); }
