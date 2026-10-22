#include "port/types.h"
extern "C" {
extern F32 lbl_803D5278[];          // frame time
void fn_802AB5A4(void*, void*, float);
}

// Script: returns the frame time.
extern "C" void fn_80010818(void* a, void* b) { fn_802AB5A4(a, b, lbl_803D5278[0]); }
