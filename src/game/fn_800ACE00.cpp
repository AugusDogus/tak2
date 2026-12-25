#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" F32 lbl_8035B344[];
extern "C" F32 lbl_8035B348[];
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_8010F2C8(char*, float, float, float, V3*);
extern "C" void fn_800ACE00(char* p, char* q) { float k = lbl_8035B344[0]; V3 v; V3* pv = &v; pv->x = k; pv->y = k; pv->z = k; SfxLoop_Stop(p + 0x448); fn_8010F2C8(q, lbl_8035B348[0], k, k, pv); }
