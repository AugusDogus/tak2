#include "port/types.h"
extern "C" char lbl_8036AEA0[];
extern "C" char* fn_8012447C(char*, int, char*);
extern "C" char* fn_80124430(char* p, int a) { PORT_F(GP(char), p, 4) = lbl_8036AEA0; PORT_F(S32, p, 0) = a; fn_8012447C(p + 8, a, p); return p; }
