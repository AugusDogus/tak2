#include "port/types.h"
extern "C" char lbl_803BF0E0[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" void fn_8003371C(char*, char*, int);
extern "C" void fn_80096CF0(char* p, int i) { S32 own; char* h = fn_802AB73C(p, i, &own); fn_8003371C(lbl_803BF0E0, h, 0); if (own && h) delete[] h; }
