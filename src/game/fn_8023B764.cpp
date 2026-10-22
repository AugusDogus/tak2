#include "port/types.h"
extern "C" { void fn_801CB1A8(void* g, const char* path); int fn_801CB398(void* g, int p, int a, int b, int c, int d, int e); void fn_801CB284(void* g); extern char lbl_803D53E4[]; }
struct O { char pad[0x80]; S32 p80; };
// The second argument is a path pushed around the call (fn_801CB1A8 takes it; PORT proto_asm 2026-10-06).
extern "C" int fn_8023B764(O* o, const char* path, int a, int b, int c, int d, int e) {
    if (path != 0) fn_801CB1A8(lbl_803D53E4, path); int r = fn_801CB398(lbl_803D53E4, o->p80, a, b, c, d, e); if (path != 0) fn_801CB284(lbl_803D53E4); return r;
}
