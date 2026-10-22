#include "port/types.h"
#include "game/vtab.h"
struct V { VS8(a) VS6(b) virtual void F(); };
extern "C" void fn_80182C60(char* p) { ((V*)(p + 0x190))->F(); }
