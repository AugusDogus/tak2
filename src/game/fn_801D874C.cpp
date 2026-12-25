#include "port/types.h"
extern "C" { int ts_PopInt(void*, void*); void fn_802A5DB4(void*, void*, int); }
extern "C" void Actor__RestoreScriptOnLoadGame(void* a, void* b) { fn_802A5DB4(a, b, ts_PopInt(a, b)); }
