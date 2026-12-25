#include "port/types.h"
extern "C" char* fn_8026C034(void);
extern "C" char* fn_8026C3A4(char*, char*, int);
extern "C" void fn_801B77D8(const char*, ...);
struct PathCam { char pad[0x18]; F32 t; char pad1c[0x24]; GP(char) path; };
extern "C" int fn_800FF848(PathCam* p, char* name) { char* old = p->path; p->path = fn_8026C3A4(fn_8026C034(), name, -1); if (p->path) { p->t = 0.0f; return 1; } p->path = old; fn_801B77D8("PathCamera::SetPath() : Path %s not found!\n", name); return 0; }
// ppcdiff-run: PPC_RET=fn_8026C3A4=0
