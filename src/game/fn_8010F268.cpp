#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(); };
extern "C" void fn_8011D364(char*);
extern "C" void fn_8010F268(char* p) { int n = 12; GP(V)* a = (GP(V)*)(p + 0x40c); fn_8011D364(p + 0x22c); do { (*a++)->F(); } while (--n); }
