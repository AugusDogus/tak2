#include "port/types.h"
extern "C" {
float Bilinear__SampleFloatGrid(char*, float, float);
}
extern "C" float fn_802FC844(char* p, float pf1, float pf2) { return Bilinear__SampleFloatGrid(p + 0x3d4, pf1, pf2); }
