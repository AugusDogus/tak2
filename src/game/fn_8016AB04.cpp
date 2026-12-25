#include "port/types.h"
extern "C" char lbl_80351D48[];
extern "C" char* strcpy(char*, const char*);
extern "C" U32 strlen(const char*);
extern "C" char* GetPathMgr(void);
extern "C" char* fn_8026C1CC(char*, char*);
extern "C" char* PathManager__FindPath(char*, char*, char*);
// Returns the paired path node (callers keep r3; retlive 2026-10-06).
extern "C" char* fn_8016AB04(char* p) { U8 buf[64]; strcpy((char*)buf, PORT_F(GP(char), p, 4)); if (buf[strlen((char*)buf) - 1] == 'A' || buf[strlen((char*)buf) - 1] == 'a') buf[strlen((char*)buf) - 1] = 'b'; else if (buf[strlen((char*)buf) - 1] == 'B' || buf[strlen((char*)buf) - 1] == 'b') buf[strlen((char*)buf) - 1] = 'a'; char* o = GetPathMgr(); return PathManager__FindPath(o, (char*)buf, fn_8026C1CC(GetPathMgr(), lbl_80351D48)); }
