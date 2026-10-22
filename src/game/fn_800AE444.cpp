#include "port/types.h"
extern "C" void fn_800AF69C(char*, int, float);
extern "C" char* fn_800AFE64(char*);
extern "C" char* fn_800AE444(char* p, int a, float dt) { char* q = p + 0x410; fn_800AF69C(q, a, dt); return fn_800AFE64(q); }
