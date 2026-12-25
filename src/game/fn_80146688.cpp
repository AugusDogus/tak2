#include "port/types.h"
extern "C" char lbl_8036B420[];
extern "C" char* fn_80146904(char*, int, char*);
extern "C" char* fn_80146688(char* p, int a) { PORT_F(GP(char), p, 4) = lbl_8036B420; PORT_F(S32, p, 0) = a; fn_80146904(p + 8, a, p); return p; }
