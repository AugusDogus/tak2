#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80190C20(char* a, const char* b);   // a string (was int: a truncated pointer on the host; 2026-10-07)
struct W { char d[0x34]; VS5(f0) virtual int s5(const char* a); };   // takes the same name string
struct O { GP(W) w; GP(char) name; };
extern "C" int fn_8023EC08(O* o, const char* a) {
    if (fn_80190C20(o->name, a) == 0) return 1;
    W* w = o->w;
    if (w) { if (w->s5(a)) return 1; }
    return 0;
}
