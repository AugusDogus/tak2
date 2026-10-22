#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F25C[]; extern "C" F32 lbl_8035F260[]; extern "C" F32 lbl_8035F264[];
extern "C" void fn_801023F8(char* p) { char* o = PORT_F(GP(char), p, 0x10); Vec3f* a = (Vec3f*)(p + 0x20); Vec3f* b = (Vec3f*)(p + 0x2c); *a = *(Vec3f*)(o + 0x34); a->y += 0.5f; b->Set(0.0f, 0.0f, -2.0f); *b = *b * *(Mtx33*)(PORT_F(GP(char), p, 0x10) + 0x40); *b += *a; }
