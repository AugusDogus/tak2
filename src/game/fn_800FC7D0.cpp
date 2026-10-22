#include "port/types.h"
extern "C" F32 lbl_8035EE44[];
extern "C" F32 lbl_8035EE48[];
extern "C" void fn_800FC7D0(F32* v) { float k = lbl_8035EE44[0]; if (__builtin_fabsf(v[0]) < k) v[0] = lbl_8035EE48[0]; if (__builtin_fabsf(v[1]) < k) v[1] = lbl_8035EE48[0]; if (__builtin_fabsf(v[2]) < k) v[2] = lbl_8035EE48[0]; }
