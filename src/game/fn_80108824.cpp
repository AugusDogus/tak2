#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F478[];
extern "C" char* fn_801084D4(char*, float); extern "C" void fn_8010817C(char*, char*, int); extern "C" Vec3f fn_80108248(char*);
static inline Vec3f Inline1(char* q) { return *(Vec3f*)(q + 0x8c); }
extern "C" Vec3f fn_80108824(char* o, char* q, float t) { if (__builtin_fabsf(t) < lbl_8035F478[0]) return *(Vec3f*)(q + 0x8c); Vec3f* b = (Vec3f*)(o + 0x3c); { Vec3f a = Inline1(q); *b = a; } char* r = fn_801084D4(o, PORT_F(F32, o, 8)); if (r) { fn_8010817C(o, r, 0); fn_8010817C(o, r, 1); Vec3f d = fn_80108248(o); return *b + d; } return *b; }
// ppcdiff-run: PPC_ARGS=f1=0.0
// ppcdiff-run: PPC_ARGS=f1=1000.0 PPC_RET=fn_801084D4=0
// ppcdiff-run: PPC_ARGS=f1=1000.0
