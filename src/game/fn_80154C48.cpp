#include "port/types.h"
extern "C" char* fn_8026C034(void);
extern "C" char* fn_8026C3A4(char*, char*, int);
extern "C" int fn_80154CB8(char*);
extern "C" int fn_80154C48(char* p, char* name) { PORT_F(S32, p, 0) = 0; char* r = fn_8026C3A4(fn_8026C034(), name, -1); PORT_F(GP(char), p, 0) = r; if (r) { if (fn_80154CB8(p)) return 1; PORT_F(S32, p, 0) = 0; } return 0; }
