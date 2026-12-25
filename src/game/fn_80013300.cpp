#include "port/types.h"
extern "C" {
float ts_PopFloat(void*, void*);
char* ts_PopInt(void*, void*);
float CPath_GetLength(void*);
void ts_PushFloat(void*, void*, float);
}

// Script (f, field): f * CPath_GetLength(field).
extern "C" void GetPathDistanceFromT(char* a, void* b) {
    float f = ts_PopFloat(a, b);
    ts_PushFloat(a, b, f * CPath_GetLength((void*)ts_PopInt(a, b)));
}
