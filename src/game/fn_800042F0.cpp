#include "port/types.h"
extern "C" { extern F32 lbl_803D527C[]; extern F32 lbl_80344E98[]; }
struct T { S32 a, b, state; F32 time; };
extern "C" void fn_800042F0(T* p) { p->state = 0; p->time = lbl_803D527C[0] + lbl_80344E98[0]; }
