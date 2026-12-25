#include "port/types.h"
extern "C" { int LoadContext__PushPath(void* g, const char* path); int LoadContext__LoadActorMotion(void* g, int p, int a, int b, int c, int d, int e); int LoadContext__PopPath(void* g); extern char gDataPath[]; }
struct O { char pad[0x80]; S32 p80; };
// The second argument is a path pushed around the call (LoadContext__PushPath takes it; PORT proto_asm 2026-10-06).
extern "C" int fn_8023B764(O* o, const char* path, int a, int b, int c, int d, int e) {
    if (path != 0) LoadContext__PushPath(gDataPath, path); int r = LoadContext__LoadActorMotion(gDataPath, o->p80, a, b, c, d, e); if (path != 0) LoadContext__PopPath(gDataPath); return r;
}
