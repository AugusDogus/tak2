#include "port/types.h"
extern "C" {
float fn_80003BEC(char*, float, float);
}
extern "C" float fn_802FC844(char* p, float pf1, float pf2) { return fn_80003BEC(p + 0x3d4, pf1, pf2); }
