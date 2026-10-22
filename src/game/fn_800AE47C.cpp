#include "port/types.h"
extern "C" void fn_800AF8D8(char*, float);
extern "C" char* fn_800AFE64(char*);
extern "C" char* fn_800AE47C(char* p, float dt) { char* q = p + 0x410; fn_800AF8D8(q, dt); return fn_800AFE64(q); }
