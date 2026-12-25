#include "port/types.h"
extern "C" char* GetPathMgr(void);
extern "C" char* PathManager__FindPath(char*, char*, int);
extern "C" int fn_80154CB8(char*);
extern "C" int fn_80154C48(char* p, char* name) { PORT_F(S32, p, 0) = 0; char* r = PathManager__FindPath(GetPathMgr(), name, -1); PORT_F(GP(char), p, 0) = r; if (r) { if (fn_80154CB8(p)) return 1; PORT_F(S32, p, 0) = 0; } return 0; }
