#include "port/types.h"
extern "C" char* GetPathMgr(void);
extern "C" char* PathManager__FindPath(char*, char*, int);
extern "C" void DebugPrintf(const char*, ...);
struct PathCam { char pad[0x18]; F32 t; char pad1c[0x24]; GP(char) path; };
extern "C" int fn_800FF848(PathCam* p, char* name) { char* old = p->path; p->path = PathManager__FindPath(GetPathMgr(), name, -1); if (p->path) { p->t = 0.0f; return 1; } p->path = old; DebugPrintf("PathCamera::SetPath() : Path %s not found!\n", name); return 0; }
