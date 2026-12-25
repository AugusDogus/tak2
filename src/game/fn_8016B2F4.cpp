#include "port/types.h"
extern "C" char lbl_8036AB78[];
extern "C" char* fn_8016B340(char*, int, char*);
extern "C" char* fn_8016B2F4(char* p, int a) { PORT_F(GP(char), p, 4) = lbl_8036AB78; PORT_F(S32, p, 0) = a; fn_8016B340(p + 8, a, p); return p; }
