#include "port/types.h"
extern "C" {
extern F32 lbl_803D5278[];          // frame time
void ts_PushFloat(void*, void*, float);
}

// Script: returns the frame time.
extern "C" void GetFrameSec(void* a, void* b) { ts_PushFloat(a, b, lbl_803D5278[0]); }
